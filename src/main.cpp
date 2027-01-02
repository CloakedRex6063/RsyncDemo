
#include "smol_math.h"
#include "math.h"
#include "render.h"
#include "audio.h"
#include "mesh_pass.h"
#include "text.h"
#include "grass.h"
#include "water.h"
#include "shaders/ground_shader.h"
#include "clouds.h"
#include "fog.h"
#include "tonemap.h"
#include "fxaa.h"
#include "frame_acc.h"
#include "precalc.h"

static ID3D11Device* device = nullptr;
static ID3D11DeviceContext* context = nullptr;
static IDXGISwapChain* swapchain = nullptr;

static ID3D11Texture2D* backbuffer = nullptr;
static ID3D11Texture2D* depth_buffer = nullptr;
static ID3D11RenderTargetView* rtv = nullptr;
static ID3D11DepthStencilView* dsv = nullptr;
static ID3D11UnorderedAccessView* uav = nullptr;

static ID3D11Texture2D* render_tex = nullptr;
static ID3D11ShaderResourceView* render_srv = nullptr;
static ID3D11UnorderedAccessView* render_uav = nullptr;
static ID3D11RenderTargetView* render_rtv = nullptr;

static ID3D11Buffer* constant_buffer = nullptr;

static ID3D11RasterizerState* rasterizer_state = nullptr;
static ID3D11DepthStencilState* depth_stencil_state = nullptr;

static ID3D11ShaderResourceView* backbuffer_srv = nullptr;
static ID3D11ShaderResourceView* depth_srv = nullptr;

static ID3D11SamplerState* sampler_state = nullptr;
static ID3D11BlendState* blend_state = nullptr;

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

    float3 sky_ambient;
    float delta_time;

    float3 sun_color;
    float sun_intensity;

    float3 cloud_ambient;
    float precalc_progress;

    float3 fog_color;
    float _p3;

    float exposure;
    float contrast;
    float saturation;
    float _p4;
};
static ConstantBuffer constant_buffer_data;
static_assert(sizeof(ConstantBuffer) % (sizeof(float4))  == 0, "To prevent alignment headaches later");

#define SMOL_INIT(...)                                                                                                  \
    __VA_ARGS__;                                                                                                        \
    DrawPrecalc<context, swapchain, constant_buffer_data.precalc_progress, constant_buffer_data, constant_buffer, uav>();

int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
#ifndef _DEBUG
    ShowCursor(0);
#endif
    Audio_Init();

    using namespace TCC;
    InitDevice<device, context, swapchain>();
    swapchain->GetBuffer(0, IID_PPV_ARGS(&backbuffer));
    device->CreateUnorderedAccessView(backbuffer, nullptr, &uav);
    device->CreateRenderTargetView(backbuffer, nullptr, &rtv);
    CreateSRV<device, backbuffer, backbuffer_srv>();

    CreateSamplerState<device, sampler_state>();

    CreateTexture2D<device, render_tex>({1920, 1080}, DXGI_FORMAT_R16G16B16A16_FLOAT);
    CreateSRV<device, render_tex, render_srv>();
    CreateUAV<device, render_tex, render_uav>();
    CreateRTV<device, render_tex, render_rtv>();

    CreateDepthBuffer<device, depth_buffer, dsv, depth_srv, 1920, 1080>();

    CreateBuffer<device, constant_buffer, BufferType::Constant>(sizeof(ConstantBuffer));
    static constexpr float NUM_INIT_STEPS = 9.f; // SMOL_TODO: INCREMENT THIS FOR EACH INIT U ADD!! (without InitPrecalc)
    InitPrecalc<device>(NUM_INIT_STEPS);
    constant_buffer_data.precalc_progress = 0.f; // draw precalc once when its 0 ;)
    DrawPrecalc<context, swapchain, constant_buffer_data.precalc_progress, constant_buffer_data, constant_buffer, uav>();
    SMOL_INIT(InitMesh<device>());
    SMOL_INIT(InitGrass<device>());
    SMOL_INIT(InitWater<device>());
    SMOL_INIT(InitClouds<device, context>());
    SMOL_INIT(InitFog<device>());
    SMOL_INIT(InitTonemap<device>());
    SMOL_INIT(InitFrameAccumulation<device>());
    SMOL_INIT(InitFXAA<device>());
    SMOL_INIT(InitText<device>());

    
    CreateVertexShader<device, ground_vs, g_ground_src>();
    CreatePixelShader<device, ground_ps, g_ground_src>();

    CreateRasterizerState<device, rasterizer_state>();
    CreateDepthStencilState<device, depth_stencil_state>();
    CreateBlendState<device, blend_state>();
    
    s_camera.Rotate(g_PI, -0.08f);

    constant_buffer_data.model.SetIdentity();
    constant_buffer_data.sun_intensity = 10.f;

    // I love 32bit
    LARGE_INTEGER frequency, previous_time;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&previous_time);

    while(!GetAsyncKeyState(VK_ESCAPE))
    {
        PeekMessageA(0, 0, 0, 0, PM_REMOVE);  

        LARGE_INTEGER current_time;
        QueryPerformanceCounter(&current_time);
        constant_buffer_data.delta_time = (float)(int)(current_time.LowPart - previous_time.LowPart) / (float)(int)frequency.LowPart;
        constant_buffer_data.time += constant_buffer_data.delta_time;
        previous_time = current_time;

        Audio_Update();

        constant_buffer_data.model = float4x4::Translation(float3(0,1,0));
        constant_buffer_data.view = s_camera.GetViewMatrix();
        constant_buffer_data.proj = s_camera.GetProjectionMatrix();
        constant_buffer_data.camera_position = s_camera.Position;
        
        UpdateGrass<constant_buffer_data>();

        const float dusk = smoothstep(0.f, 10.f, constant_buffer_data.time);
        constant_buffer_data.sky_ambient = lerp(float3(0.45f, 0.55f, 0.7f), float3(0.36f, 0.36f, 0.5f), dusk);
        constant_buffer_data.sun_color = lerp(float3(1.0f, 0.95f, 0.85f), float3(1.0f, 0.62f, 0.34f), dusk);
        constant_buffer_data.cloud_ambient = lerp(float3(0.62f, 0.7f, 0.82f), float3(0.42f, 0.37f, 0.5f), dusk);
        constant_buffer_data.fog_color = lerp(float3(0.4f, 0.5f, 0.68f), float3(0.42f, 0.46f, 0.5f), dusk);

        constant_buffer_data.exposure = 1.f;
        constant_buffer_data.contrast = 1.f;
        constant_buffer_data.saturation = 1.15f;

        UpdateConstantBuffer<context, constant_buffer>(constant_buffer_data);

        UpdateWater<context>();
        UpdateClouds<context>(s_camera, dusk);

        float3 sky_color = lerp(float3(0.392f, 0.584f, 0.929f), float3(0.4f, 0.45f, 0.7f), dusk);
        sky_color.x = static_cast<float>(pow(sky_color.x, 2.2));
        sky_color.y = static_cast<float>(pow(sky_color.y, 2.2));
        sky_color.z = static_cast<float>(pow(sky_color.z, 2.2));
        const float clear_color[4] = {sky_color.x, sky_color.y, sky_color.z, 1.f};
        context->ClearRenderTargetView(render_rtv, clear_color);
        context->ClearDepthStencilView(dsv, D3D11_CLEAR_DEPTH, 1.0, 1);

        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        static constexpr D3D11_VIEWPORT viewport = { 0, 0, 1920, 1080, 0, 1 };
        context->RSSetViewports(1, &viewport);
        context->RSSetState(rasterizer_state);

        context->OMSetRenderTargets(1, &render_rtv, dsv);
        context->OMSetDepthStencilState(depth_stencil_state, 0);
        context->OMSetBlendState(blend_state, nullptr, 0xffffffff);

        ID3D11Buffer* constant_buffers[] = {constant_buffer, cloud_cbuf};
        context->VSSetConstantBuffers(0, 2, constant_buffers);
        context->CSSetConstantBuffers(0, 2, constant_buffers);
        context->PSSetConstantBuffers(0, 2, constant_buffers);

        context->VSSetShaderResources(1, 1, &weather_srv);
        context->PSSetShaderResources(1, 1, &weather_srv);
        context->VSSetSamplers(0, 1, &sampler_state);
        context->PSSetSamplers(0, 1, &sampler_state);

        // meshgen render pass
        DrawMesh<context>();

        // grass pass (but im not a rapper)
        DrawGrass<context>();

        DrawWater<context, constant_buffer>();

        // clouds
        DrawClouds<context, render_uav, depth_srv, sampler_state, constant_buffer>();

        DrawFog<context, render_uav, depth_srv, sampler_state, constant_buffer>();

        context->OMSetRenderTargets(1, &rtv, dsv);

        DrawTonemap<context, uav, render_srv>();

        DrawFXAA<context, backbuffer, uav>();

        DrawFrameAccumulation<context, uav, constant_buffer>();

        // text render pass
        DrawTextQuad<context, rtv, dsv, sampler_state>();

        swapchain->Present(1, 0);
    }
    Audio_Destroy();
}