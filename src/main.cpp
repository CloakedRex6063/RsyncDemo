
#include "smol_math.h"
#include "render.h"
#include "mesh.h"
#include "audio.h"
#include "texture.h"
#include "shaders/cube_shader.h"
#include "shaders/texquad_shader.h"
#include "shaders/grass_shader.h"
#include "shaders/ground_shader.h"
#include "shaders/noisetex_shader.h"
#include "shaders/cloud_shader.h"
#include "shaders/weather_shader.h"

static ID3D11Device* device = nullptr;
static ID3D11DeviceContext* context = nullptr;
static IDXGISwapChain* swapchain = nullptr;

static ID3D11Texture2D* backbuffer = nullptr;
static ID3D11Texture2D* depth_buffer = nullptr;
static ID3D11RenderTargetView* rtv = nullptr;
static ID3D11DepthStencilView* dsv = nullptr;
static ID3D11UnorderedAccessView* uav = nullptr;  

static ID3D11VertexShader* vs = nullptr;
static ID3D11PixelShader* ps = nullptr;
static ID3D11VertexShader* quad_vs = nullptr;
static ID3D11PixelShader* quad_ps = nullptr;
static ID3D11VertexShader* grass_vs = nullptr;
static ID3D11VertexShader* grass_far_vs = nullptr;
static ID3D11PixelShader* grass_ps = nullptr;
static ID3D11ComputeShader* grass_cs = nullptr;
static ID3D11VertexShader* ground_vs = nullptr;
static ID3D11PixelShader* ground_ps = nullptr;
static ID3D11ComputeShader* cloud_noise_cs = nullptr;
static ID3D11ComputeShader* cloud_cs = nullptr;
static ID3D11ComputeShader* weather_cs = nullptr;

static ID3D11Buffer* constant_buffer = nullptr;
static ID3D11Buffer* cloud_cbuf = nullptr;
static ID3D11Buffer* vbuf = nullptr;
static ID3D11Buffer* ibuf = nullptr;
static ID3D11Buffer* quad_vbuf = nullptr;
static ID3D11Buffer* indirect_grass_buffer = nullptr;
static ID3D11Buffer* visible_chunks_buffer = nullptr;
static ID3D11Buffer* visible_far_chunks_buffer = nullptr;
static ID3D11Buffer* grass_index_buffer = nullptr;

static ID3D11InputLayout* input_layout = nullptr;
static ID3D11InputLayout* q_input_layout = nullptr;

static ID3D11RasterizerState* rasterizer_state = nullptr;
static ID3D11DepthStencilState* depth_stencil_state = nullptr;

static ID3D11Texture2D* test_tex2d = nullptr;
static ID3D11Texture3D* worley_tex3d = nullptr;
static ID3D11Texture3D* erosion_tex3d = nullptr;
static ID3D11Texture2D* weather_tex2d = nullptr;

static ID3D11ShaderResourceView* test_srv = nullptr;
static ID3D11ShaderResourceView* visible_chunks_srv = nullptr;
static ID3D11ShaderResourceView* visible_far_chunks_srv = nullptr;
static ID3D11ShaderResourceView* backbuffer_srv = nullptr;
static ID3D11ShaderResourceView* depth_srv = nullptr;
static ID3D11ShaderResourceView* worley_srv = nullptr;
static ID3D11ShaderResourceView* erosion_srv = nullptr;
static ID3D11ShaderResourceView* weather_srv = nullptr;

static ID3D11UnorderedAccessView* visible_chunks_uav = nullptr;
static ID3D11UnorderedAccessView* visible_far_chunks_uav = nullptr;
static ID3D11UnorderedAccessView* worley_uav = nullptr;
static ID3D11UnorderedAccessView* weather_uav = nullptr;
static ID3D11UnorderedAccessView* erosion_uav = nullptr;
static ID3D11SamplerState* sampler_state = nullptr;
static ID3D11BlendState* blend_state = nullptr;

static Mesh s_sphere;
static Camera s_camera;

struct ConstantBuffer
{
    float4x4 model;
    float4x4 view;
    float4x4 proj;

    float height;
    float width;
    float spacing;
    float time;

    float grid_x;
    float grid_y;
    float thinning_distance;
    float far_blade_distance;

    float3 camera_position;
    u32 blade_chunk;

    u32 max_blades;
    u32 min_blades;
    float wind_speed;
    float wind_strength;
};
struct CloudConstantBuffer {
    float4x4 InverseProj;
    float4x4 InvView;
    float3 CamPos;   float _p0;
    float3 LightPos; float _p1;
    float3 BoxMin;   float _p2;
    float3 BoxMax;   float _p3;
};
static ConstantBuffer constant_buffer_data;
static CloudConstantBuffer cloud_cbuf_data;
static_assert(sizeof(ConstantBuffer) % (sizeof(float4))  == 0, "To prevent alignment headaches later");
static_assert(sizeof(CloudConstantBuffer) % (sizeof(float4))  == 0, "To prevent alignment headaches later");

static float quad_vertices[] = { // x, y, u, v
    -0.5f,  0.5f, 0.f, 0.f,
    0.5f, -0.5f, 1.f, 1.f,
    -0.5f, -0.5f, 0.f, 1.f,
    -0.5f,  0.5f, 0.f, 0.f,
    0.5f,  0.5f, 1.f, 0.f,
    0.5f, -0.5f, 1.f, 1.f
};
static u32 quad_stride = 4 * sizeof(float);
static u32 quad_num_verts = sizeof(quad_vertices) / quad_stride;

static float torus_sdf(float3 p) {
    float2 t = float2(1.5f, 0.25f);
    float length_bs = length(float2(p.x, p.z));
    float2 q = float2(length_bs - t.x, p.y);
    return length(q) - t.y;
}

struct DrawIndexedIndirectArgs
{
    uint index_count;
    uint instance_count;
    uint start_index;
    int base_vertex;
    uint start_instance;
};

static constexpr u8 blade_indices[] = {
    0, 1, 2,   2, 1, 3,
    2, 3, 4,   4, 3, 5,
    4, 5, 6,   6, 5, 7,
    6, 7, 8,   8, 7, 9,
    8, 9, 10, 
};

// Blades in one patch
static constexpr u32 blades = 1024;
static constexpr u32 min_blades = 64;
// Hack for draw indirect count, by dividing the patch into chunks
// where each "chunk" is a seperate instance
// so if u only need to do say 128 blades
// 2 instances are drawn as 64 blades each
// could technically do one blade per instance, 
// but low vertex counts are terrible for occupancy
static constexpr u32 blade_chunk = 64;
static constexpr u32 grid_size = 128;
static constexpr u32 grass_groups = (grid_size + 32 - 1) / 32; // 32 = cs dispatch width
static constexpr u32 blade_verts = 11;
static constexpr u32 blade_index_count = 27;
static constexpr u32 far_blade_verts = 5;
static constexpr u32 far_blade_index_count = 9;

static ID3D11UnorderedAccessView* null_uav = nullptr;
    
int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    Audio_Init();

    using namespace TCC;
    InitDevice<device, context, swapchain>();
    swapchain->GetBuffer(0, IID_PPV_ARGS(&backbuffer));
    device->CreateUnorderedAccessView(backbuffer, nullptr, &uav);
    device->CreateRenderTargetView(backbuffer, nullptr, &rtv);
    CreateSRV<device, backbuffer, backbuffer_srv>();

    GenerateMesh(36, 0.15f, float3(-3.f, -3.f, -3.f), torus_sdf, &s_sphere);

    static constexpr int2 TEXT_RES = {512, 256};
    static constexpr int2 TEXT_POS = {32, 32};
    static constexpr u32 TEXT_SIZE = 72;
    u8* text_mem = new u8[TEXT_RES.x * TEXT_RES.y * 4];
    GenerateText(TEXT_RES, TEXT_POS, TEXT_SIZE, "bullshit", text_mem);
    CreateTexture2D<device, test_tex2d>(TEXT_RES, DXGI_FORMAT_R8G8B8A8_UNORM, text_mem);
    CreateSRV<device, test_tex2d, test_srv>();
    CreateSamplerState<device, sampler_state>();

    static constexpr u32 WORLEY_RES = 128;
    static constexpr u32 EROSION_RES = 32;
    static constexpr u32 WEATHER_RES = 512;
    // SMOL_TODO: replace these heap allocs with scratch memory......... (IT ADDS 1.5k BYTES TO EXE WHEN USED FOR FUCKS SAKE)
    //u16* worley_mem = new u16[WORLEY_RES * WORLEY_RES * WORLEY_RES * 4];
    //u16* erosion_mem = new u16[EROSION_RES * EROSION_RES * EROSION_RES * 4];
    //u16* weather_mem = new u16[WEATHER_RES * WEATHER_RES * 4];
    //GenerateWorley(WORLEY_RES, worley_mem);
    //GenerateErosion(EROSION_RES, erosion_mem);
    //GenerateWeather(WEATHER_RES, weather_mem);
    CreateTexture3D<device, worley_tex3d>(uint3(WORLEY_RES), DXGI_FORMAT_R16G16B16A16_FLOAT);
    CreateTexture3D<device, erosion_tex3d>(uint3(EROSION_RES), DXGI_FORMAT_R16G16B16A16_FLOAT);
    CreateTexture2D<device, weather_tex2d>(int2(WEATHER_RES), DXGI_FORMAT_R16G16B16A16_FLOAT);
    CreateSRV<device, worley_tex3d, worley_srv>();
    CreateSRV<device, erosion_tex3d, erosion_srv>();
    CreateSRV<device, weather_tex2d, weather_srv>();
    CreateUAV<device, worley_tex3d, worley_uav>();
    CreateUAV<device, erosion_tex3d, erosion_uav>();
    CreateUAV<device, weather_tex2d, weather_uav>();

    CreateBuffer<device, vbuf, BufferType::Vertex>(s_sphere.vertex_count * sizeof(Vertex), s_sphere.verts);
    CreateBuffer<device, ibuf, BufferType::Index>(s_sphere.index_count * sizeof(u32), s_sphere.indices);
    CreateBuffer<device, quad_vbuf, BufferType::Vertex>(sizeof(quad_vertices), quad_vertices);

    CreateDepthBuffer<device, depth_buffer, dsv, depth_srv, 1920, 1080>();

    CreateBuffer<device, constant_buffer, BufferType::Constant>(sizeof(ConstantBuffer));
    CreateBuffer<device, cloud_cbuf, BufferType::Constant>(sizeof(CloudConstantBuffer));
    DrawIndexedIndirectArgs args[]
    {
        { .index_count = blade_chunk * blade_index_count },
        { .index_count = blade_chunk * far_blade_index_count, .start_index = blade_chunk * blade_index_count },
    };
    CreateBuffer<device, indirect_grass_buffer, BufferType::Indirect>(sizeof(args), args); 

    static constexpr u32 max_grass_count = grid_size * grid_size * (blades / blade_chunk);
    CreateBuffer<device, visible_chunks_buffer, BufferType::Structured>(max_grass_count * sizeof(float4), nullptr, sizeof(float4));
    D3D11_UNORDERED_ACCESS_VIEW_DESC uav_desc = {
        .Format = DXGI_FORMAT_UNKNOWN,
        .ViewDimension = D3D11_UAV_DIMENSION_BUFFER,
        .Buffer = { .NumElements = max_grass_count, .Flags = D3D11_BUFFER_UAV_FLAG_APPEND },
    };
    device->CreateUnorderedAccessView(visible_chunks_buffer, &uav_desc, &visible_chunks_uav);
    device->CreateShaderResourceView(visible_chunks_buffer, nullptr, &visible_chunks_srv);
    CreateBuffer<device, visible_far_chunks_buffer, BufferType::Structured>(max_grass_count * sizeof(float4), nullptr, sizeof(float4));
    device->CreateUnorderedAccessView(visible_far_chunks_buffer, &uav_desc, &visible_far_chunks_uav);
    device->CreateShaderResourceView(visible_far_chunks_buffer, nullptr, &visible_far_chunks_srv);

    // Stupid hack for no draw indirect count, since now "instances" are just chunks of patches
    // Could prolly do another compute pass for blades, but GPU no likey 11 vertex instancing
    static u16 grass_indices[blade_chunk * (blade_index_count + far_blade_index_count)];
    for (u32 i = 0; i < blade_chunk * blade_index_count; i++)
        grass_indices[i] = (i / blade_index_count) * blade_verts + blade_indices[i % blade_index_count];
    for (u32 i = 0; i < blade_chunk * far_blade_index_count; i++)
        grass_indices[blade_chunk * blade_index_count + i] = (i / far_blade_index_count) * far_blade_verts + blade_indices[i % far_blade_index_count];

    CreateBuffer<device, grass_index_buffer, BufferType::Index>(sizeof(grass_indices), grass_indices);

    CreateVertexShader<device, input_layout, vs, g_cube_src>();
    CreatePixelShader<device, ps, g_cube_src>();
    CreateVertexShader<device, q_input_layout, quad_vs, g_texquad_src, true>(); // bool is for quad
    CreatePixelShader<device, quad_ps, g_texquad_src>();
    
    CreateVertexShader<device, grass_vs, g_grass_src>();
    static constexpr D3D_SHADER_MACRO grass_far_macros[] = { { "FAR_BLADES", "1" }, { nullptr, nullptr } };
    CreateVertexShader<device, grass_far_vs, g_grass_src>(grass_far_macros);
    CreatePixelShader<device, grass_ps, g_grass_src>();
    CreateVertexShader<device, ground_vs, g_ground_src>();
    CreatePixelShader<device, ground_ps, g_ground_src>();
    static constexpr D3D_SHADER_MACRO grass_cs_macros[] = { { "CS", "1" }, { nullptr, nullptr } };
    CreateComputeShader<device, grass_cs, g_grass_src, grass_cs_macros>();

    CreateComputeShader<device, cloud_noise_cs, g_noisetex_src>();
    CreateComputeShader<device, weather_cs, g_weather_src>();

    ID3D11UnorderedAccessView* uavs[] = {worley_uav, erosion_uav};
    context->CSSetUnorderedAccessViews(0, 2, uavs, nullptr);
    context->CSSetShader(cloud_noise_cs, nullptr, 0);
    context->Dispatch(16, 16, 16);
    context->CSSetUnorderedAccessViews(0, 2, &null_uav, nullptr);
    context->CSSetShader(weather_cs, nullptr, 0);
    context->CSSetUnorderedAccessViews(0, 1, &weather_uav, nullptr);
    context->Dispatch(512 / 8,  512 / 8, 1);
    context->CSSetUnorderedAccessViews(0, 1, &null_uav, nullptr);

    CreateComputeShader<device, cloud_cs, g_cloud_src>();

    CreateRasterizerState<device, rasterizer_state>();
    CreateDepthStencilState<device, depth_stencil_state>();
    CreateBlendState<device, blend_state>();
    
    s_camera.Rotate(g_PI, -0.08f);

    constant_buffer_data.model.SetIdentity();
    cloud_cbuf_data.BoxMin = float3(-2e3f, 80.f, -2e3f);
    cloud_cbuf_data.BoxMax = float3( 2e3f, 350.f, 2e3f);
    cloud_cbuf_data.LightPos = float3(0.6f, .45f, 0.3f);

    // I love 32bit
    LARGE_INTEGER frequency, previous_time;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&previous_time);

    while(!GetAsyncKeyState(VK_ESCAPE))
    {
        PeekMessageA(0, 0, 0, 0, PM_REMOVE);  

        Audio_Update();

        cloud_cbuf_data.InverseProj = s_camera.GetProjectionMatrix().Inverted();
        cloud_cbuf_data.InvView = s_camera.GetViewMatrix().Inverted();
        cloud_cbuf_data.CamPos = s_camera.Position;
        UpdateConstantBuffer<context, cloud_cbuf>(cloud_cbuf_data);

        constant_buffer_data.model = float4x4::Translation(float3(0,1,0));
        constant_buffer_data.view = s_camera.GetViewMatrix();
        constant_buffer_data.proj = s_camera.GetProjectionMatrix();
        constant_buffer_data.height = 0.5f;
        constant_buffer_data.grid_x = (float)grid_size; 
        constant_buffer_data.grid_y = (float)grid_size;
        constant_buffer_data.spacing = 2.5f;
        constant_buffer_data.width = 0.05f;
        constant_buffer_data.camera_position = s_camera.Position;
        constant_buffer_data.thinning_distance = 100.f;
        constant_buffer_data.max_blades = blades;
        constant_buffer_data.min_blades = min_blades;
        constant_buffer_data.blade_chunk = blade_chunk;
        constant_buffer_data.far_blade_distance = 40.f;
        constant_buffer_data.wind_speed = 0.5f;
        constant_buffer_data.wind_strength = 0.33f;
        LARGE_INTEGER current_time;
        QueryPerformanceCounter(&current_time);
        constant_buffer_data.time += (float)(int)(current_time.LowPart - previous_time.LowPart) / (float)(int)frequency.LowPart;
        previous_time = current_time;
        UpdateConstantBuffer<context, constant_buffer>(constant_buffer_data);

        static constexpr float clear_color[4] = {0.392f, 0.584f, 0.929f, 1.f};
        context->ClearRenderTargetView(rtv, clear_color);
        context->ClearDepthStencilView(dsv, D3D11_CLEAR_DEPTH, 1.0, 1);

        // meshgen render pass
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        static constexpr D3D11_VIEWPORT viewport = { 0, 0, 1920, 1080, 0, 1 };
        context->RSSetViewports(1, &viewport);
        context->RSSetState(rasterizer_state);

        context->OMSetRenderTargets(1, &rtv, dsv);
        context->OMSetDepthStencilState(depth_stencil_state, 0);
        context->OMSetBlendState(blend_state, nullptr, 0xffffffff);

        context->VSSetConstantBuffers(0, 1, &constant_buffer);
        context->CSSetConstantBuffers(0, 1, &constant_buffer);

        context->IASetInputLayout(input_layout);
        static constexpr UINT stride = sizeof(Vertex);
        static constexpr UINT offset = 0;
        context->IASetVertexBuffers(0, 1, &vbuf, &stride, &offset);
        context->IASetIndexBuffer(ibuf, DXGI_FORMAT_R32_UINT, 0);

        
        context->VSSetShader(vs, nullptr, 0);
        context->PSSetShader(ps, nullptr, 0);

        // draw yo shit here
        context->DrawIndexed(s_sphere.index_count, 0, 0);

        // grass pass (but im not a rapper)
        static constexpr UINT zeros[2] = {};
        ID3D11UnorderedAccessView* chunk_uavs[] = {visible_chunks_uav, visible_far_chunks_uav};
        context->CSSetUnorderedAccessViews(0, 2, chunk_uavs, zeros);
        context->CSSetShader(grass_cs, nullptr, 0);
        context->Dispatch(grass_groups, grass_groups, 1);
        ID3D11UnorderedAccessView* null_uavs[2] = {};
        context->CSSetUnorderedAccessViews(0, 2, null_uavs, nullptr);

        context->CopyStructureCount(indirect_grass_buffer, 4, visible_chunks_uav);
        context->CopyStructureCount(indirect_grass_buffer, sizeof(DrawIndexedIndirectArgs) + 4, visible_far_chunks_uav);

        context->IASetInputLayout(nullptr);

        context->IASetIndexBuffer(grass_index_buffer, DXGI_FORMAT_R16_UINT, 0);
        context->VSSetShader(grass_vs, nullptr, 0);
        context->PSSetShader(grass_ps, nullptr, 0);
        context->VSSetShaderResources(0, 1, &visible_chunks_srv);
        context->DrawIndexedInstancedIndirect(indirect_grass_buffer, 0);

        // Cheaper version with far blades, saves a fuck ton of time
        context->VSSetShader(grass_far_vs, nullptr, 0);
        context->VSSetShaderResources(0, 1, &visible_far_chunks_srv);
        context->DrawIndexedInstancedIndirect(indirect_grass_buffer, sizeof(DrawIndexedIndirectArgs));

        // Add ground to remove the spacing in between
        context->VSSetShader(ground_vs, nullptr, 0);
        context->PSSetShader(ground_ps, nullptr, 0);
        context->Draw(6, 0);

        // clouds
        context->OMSetRenderTargets(0, nullptr, nullptr);
        context->CSSetConstantBuffers(1, 1, &cloud_cbuf);
        context->CSSetUnorderedAccessViews(0, 1, &uav, nullptr);
        ID3D11ShaderResourceView* srv_arr[] = {depth_srv, worley_srv, erosion_srv, weather_srv};
        context->CSSetShaderResources(0, 4, srv_arr);
        context->CSSetSamplers(0, 1, &sampler_state);
        context->CSSetShader(cloud_cs, nullptr, 0);
        context->Dispatch(1920 / 8 + 1, 1080 / 8 + 1, 1);
        ID3D11ShaderResourceView* view = nullptr;
        context->CSSetShaderResources(0, 1, &view);
        context->CSSetUnorderedAccessViews(0, 1, &null_uav, nullptr);

        // text render pass
        context->IASetInputLayout(q_input_layout);
        context->OMSetRenderTargets(1, &rtv, dsv);
        context->VSSetShader(quad_vs, nullptr, 0);
        context->PSSetShader(quad_ps, nullptr, 0);
        context->PSSetShaderResources(0, 1, &test_srv);
        context->PSSetSamplers(0, 1, &sampler_state);
        context->IASetVertexBuffers(0, 1, &quad_vbuf, &quad_stride, &offset);
        context->Draw(quad_num_verts, 0);

        swapchain->Present(1, 0);
    }
    Audio_Destroy();
    //delete[] worley_mem;
    //delete[] erosion_mem; 
    //delete[] weather_mem;
    delete[] text_mem;
}