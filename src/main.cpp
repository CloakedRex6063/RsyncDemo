
#include "smol_math.h"
#include "render.h"
#include "mesh.h"
#include "audio.h"
#include "shaders/cube_shader.h"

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
static ID3D11ComputeShader* cs = nullptr;
static ID3D11Buffer* constant_buffer = nullptr;
static ID3D11InputLayout* input_layout = nullptr;
static ID3D11RasterizerState* rasterizer_state = nullptr;
static ID3D11DepthStencilState* depth_stencil_state = nullptr;
static ID3D11Buffer* vbuf = nullptr;
static ID3D11Buffer* ibuf = nullptr;
static Mesh s_sphere;

struct ConstantBuffer
{
    float4x4 model;
    float4x4 view;
    float4x4 proj;
};
static ConstantBuffer constant_buffer_data;
static_assert(sizeof(ConstantBuffer) % (sizeof(float4))  == 0, "To prevent alignment headaches later");

static float sphere_sdf_test(float3 p) {
	return length(p) - 2.f;
}

static float torus_sdf(float3 p) {
    float2 t = float2(1.5f, 0.25f);
    float length_bs = length(float2(p.x, p.z));
    float2 q = float2(length_bs - t.x, p.y);
    return length(q) - t.y;
}
    
int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    Audio_Init();

    using namespace TCC;
    TCC::InitDevice<device, context, swapchain>();
    swapchain->GetBuffer(0, IID_PPV_ARGS(&backbuffer));
    device->CreateUnorderedAccessView(backbuffer, nullptr, &uav);
    device->CreateRenderTargetView(backbuffer, nullptr, &rtv);

    GenerateMesh(36, 0.15f, float3(-3.f, -3.f, -3.f), torus_sdf, &s_sphere);

    CreateBuffer<device, vbuf>(BufferType::Vertex, s_sphere.vertex_count * sizeof(Vertex), s_sphere.verts);
    CreateBuffer<device, ibuf>(BufferType::Index, s_sphere.index_count * sizeof(u32), s_sphere.indices);

    TCC::CreateDepthBuffer<device, depth_buffer, dsv, 1920, 1080>();

    TCC::CreateBuffer<device, constant_buffer>(BufferType::Constant, sizeof(ConstantBuffer));
    //TCC::CreateComputeShader<device, cs, g_test_cs_src>();

    TCC::CreateVertexShader<device, input_layout, vs, g_cube_src>();
    TCC::CreatePixelShader<device, ps, g_cube_src>();

    CreateRasterizerState<device, rasterizer_state>();
    CreateDepthStencilState<device, depth_stencil_state>();

    constant_buffer_data.model.SetIdentity();

    while(!GetAsyncKeyState(VK_ESCAPE))
    {
        PeekMessageA(0, 0, 0, 0, PM_REMOVE);  

        Audio_Update();

        constant_buffer_data.view.SetLookAtRH(float3(0, 2, 5), float3(0, 0, 0), float3(0, 1, 0));
        constant_buffer_data.proj.SetPerspectiveFovRH(1.0f, 1920.f / 1080.f, 0.1f, 100.f);
        TCC::UpdateConstantBuffer<context, constant_buffer>(constant_buffer_data);

        static constexpr float clear_color[4] = {0.392f, 0.584f, 0.929f, 1.f};
        context->ClearRenderTargetView(rtv, clear_color);
        context->ClearDepthStencilView(dsv, D3D11_CLEAR_DEPTH, 1.0, 1);

        // 
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        context->IASetInputLayout(input_layout);
        static constexpr UINT stride = sizeof(Vertex);
        static constexpr UINT offset = 0;
        context->IASetVertexBuffers(0, 1, &vbuf, &stride, &offset);
        context->IASetIndexBuffer(ibuf, DXGI_FORMAT_R32_UINT, 0);

        context->VSSetConstantBuffers(0, 1, &constant_buffer);
        context->VSSetShader(vs, nullptr, 0);
        context->PSSetShader(ps, nullptr, 0);

        static constexpr D3D11_VIEWPORT viewport = { 0, 0, 1920, 1080, 0, 1 };
        context->RSSetViewports(1, &viewport);
        context->RSSetState(rasterizer_state);

        context->OMSetRenderTargets(1, &rtv, dsv);
        context->OMSetDepthStencilState(depth_stencil_state, 0);
        context->OMSetBlendState(nullptr, nullptr, 0xffffffff);

        // draw yo shit here
        context->DrawIndexed(s_sphere.index_count, 0, 0);

        // context->CSSetShader(cs, nullptr, 0);
        // context->CSSetUnorderedAccessViews(0, 1, &uav, nullptr);
        // context->CSSetConstantBuffers(0, 1, &constant_buffer);
        // context->Dispatch(1280/8, 720/8, 1);

        swapchain->Present(1, 0);
    }
    Audio_Destroy();
}