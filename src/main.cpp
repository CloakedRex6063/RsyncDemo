
#include "smol_math.h"
#include "render.h"
#include "audio.h"
#include "mesh_pass.h"
#include "text.h"
#include "grass.h"
#include "shaders/ground_shader.h"
#include "clouds.h"
#include "fxaa.h"

static ID3D11Device* device = nullptr;
static ID3D11DeviceContext* context = nullptr;
static IDXGISwapChain* swapchain = nullptr;

static ID3D11Texture2D* backbuffer = nullptr;
static ID3D11Texture2D* depth_buffer = nullptr;
static ID3D11RenderTargetView* rtv = nullptr;
static ID3D11DepthStencilView* dsv = nullptr;
static ID3D11UnorderedAccessView* uav = nullptr;  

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
};
static ConstantBuffer constant_buffer_data;
static_assert(sizeof(ConstantBuffer) % (sizeof(float4))  == 0, "To prevent alignment headaches later");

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

    CreateDepthBuffer<device, depth_buffer, dsv, depth_srv, 1920, 1080>();

    CreateBuffer<device, constant_buffer, BufferType::Constant>(sizeof(ConstantBuffer));
    InitMesh<device>();
    InitGrass<device>();
    InitClouds<device, context>();
    InitFXAA<device>();
    InitText<device>();

    
    CreateVertexShader<device, ground_vs, g_ground_src>();
    CreatePixelShader<device, ground_ps, g_ground_src>();

    CreateRasterizerState<device, rasterizer_state>();
    CreateDepthStencilState<device, depth_stencil_state>();
    CreateBlendState<device, blend_state>();
    
    s_camera.Rotate(g_PI, -0.08f);

    constant_buffer_data.model.SetIdentity();

    // I love 32bit
    LARGE_INTEGER frequency, previous_time;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&previous_time);

    while(!GetAsyncKeyState(VK_ESCAPE))
    {
        PeekMessageA(0, 0, 0, 0, PM_REMOVE);  

        LARGE_INTEGER current_time;
        QueryPerformanceCounter(&current_time);
        constant_buffer_data.time += (float)(int)(current_time.LowPart - previous_time.LowPart) / (float)(int)frequency.LowPart;
        previous_time = current_time;

        Audio_Update();

        constant_buffer_data.model = float4x4::Translation(float3(0,1,0));
        constant_buffer_data.view = s_camera.GetViewMatrix();
        constant_buffer_data.proj = s_camera.GetProjectionMatrix();
        constant_buffer_data.camera_position = s_camera.Position;
        
        UpdateGrass<constant_buffer_data>();

        UpdateConstantBuffer<context, constant_buffer>(constant_buffer_data);

        UpdateClouds<context>(s_camera);

        static constexpr float clear_color[4] = {0.392f, 0.584f, 0.929f, 1.f};
        context->ClearRenderTargetView(rtv, clear_color);
        context->ClearDepthStencilView(dsv, D3D11_CLEAR_DEPTH, 1.0, 1);

        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        static constexpr D3D11_VIEWPORT viewport = { 0, 0, 1920, 1080, 0, 1 };
        context->RSSetViewports(1, &viewport);
        context->RSSetState(rasterizer_state);

        context->OMSetRenderTargets(1, &rtv, dsv);
        context->OMSetDepthStencilState(depth_stencil_state, 0);
        context->OMSetBlendState(blend_state, nullptr, 0xffffffff);

        context->VSSetConstantBuffers(0, 1, &constant_buffer);
        context->CSSetConstantBuffers(0, 1, &constant_buffer);

        // meshgen render pass
        DrawMesh<context>();

        // grass pass (but im not a rapper)
        DrawGrass<context>();

        // clouds
        DrawClouds<context, uav, depth_srv, sampler_state, constant_buffer>();

        DrawFXAA<context, backbuffer, uav>();

        // text render pass
        DrawTextQuad<context, rtv, dsv, sampler_state>();

        swapchain->Present(1, 0);
    }
    Audio_Destroy();
}