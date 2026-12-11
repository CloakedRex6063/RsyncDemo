
#include "smol_math.h"
#include "render.h"
#include "shaders/cube_shader.h"

ID3D11Device* device = nullptr;
ID3D11DeviceContext* context = nullptr;
IDXGISwapChain* swapchain = nullptr;

ID3D11Texture2D* backbuffer = nullptr;
ID3D11Texture2D* depth_buffer = nullptr;
ID3D11RenderTargetView* rtv = nullptr;
ID3D11DepthStencilView* dsv = nullptr;
ID3D11UnorderedAccessView* uav = nullptr;  

ID3D11VertexShader* vs = nullptr;
ID3D11PixelShader* ps = nullptr;
ID3D11ComputeShader* cs = nullptr;
ID3D11Buffer* constant_buffer = nullptr;



struct ConstantBuffer
{
    float4x4 model;
    float4x4 view;
    float4x4 proj;
} constant_buffer_data;
static_assert(sizeof(ConstantBuffer) % (sizeof(float4))  == 0, "To prevent alignment headaches later");

int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    TCC::InitDevice<device, context, swapchain>();
    swapchain->GetBuffer(0, IID_PPV_ARGS(&backbuffer));
    device->CreateUnorderedAccessView(backbuffer, nullptr, &uav);
    device->CreateRenderTargetView(backbuffer, nullptr, &rtv);
    TCC::CreateDepthBuffer<device, depth_buffer, dsv, 1280, 720>();

    TCC::CreateConstantBuffer<device, constant_buffer, sizeof(ConstantBuffer)>();
    //TCC::CreateComputeShader<device, cs, g_test_cs_src>();

    TCC::CreateVertexShader<device, vs, g_cube_src>();
    TCC::CreatePixelShader<device, ps, g_cube_src>();

    constant_buffer_data.model.SetIdentity();

    while(!GetAsyncKeyState(VK_ESCAPE))
    {
        PeekMessageA(0, 0, 0, 0, PM_REMOVE);  

        constant_buffer_data.view.SetLookAtRH(float3(0, 2, 5), float3(0, 0, 0), float3(0, 1, 0));
        constant_buffer_data.proj.SetPerspectiveFovRH(1.0f, 1280.f / 720.f, 0.1f, 100.f);
        TCC::UpdateConstantBuffer<context, constant_buffer>(constant_buffer_data);

        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

        static constexpr D3D11_VIEWPORT viewport = { 0, 0, 1280, 720, 0, 1 };
        context->RSSetViewports(1, &viewport);

        context->VSSetConstantBuffers(0, 1, &constant_buffer);
        context->VSSetShader(vs, nullptr, 0);
        context->PSSetShader(ps, nullptr, 0);

        static constexpr float clear_color[4] = {0.392f, 0.584f, 0.929f, 1.f};
        context->ClearRenderTargetView(rtv, clear_color);
        context->ClearDepthStencilView(dsv, D3D11_CLEAR_DEPTH, 1.0, 1);
        context->OMSetRenderTargets(1, &rtv, dsv);
        context->Draw(36, 0);

        // context->CSSetShader(cs, nullptr, 0);
        // context->CSSetUnorderedAccessViews(0, 1, &uav, nullptr);
        // context->CSSetConstantBuffers(0, 1, &constant_buffer);
        // context->Dispatch(1280/8, 720/8, 1);

        swapchain->Present(1, 0);
    }
}