#define WIN32_LEAN_AND_MEAN
#include "windows.h"
#include "d3d11.h"

ID3D11Device* device = NULL;
ID3D11DeviceContext* context = NULL;
IDXGISwapChain* swapchain = NULL;
ID3D11Texture2D* backbuffer = NULL;
ID3D11RenderTargetView* view = NULL;

static DXGI_SWAP_CHAIN_DESC swapchain_desc = 
{
    .BufferDesc = {
        .Width  = 1280,
        .Height = 720,
        .Format = DXGI_FORMAT_R8G8B8A8_UNORM,
    },
    .SampleDesc   = { .Count = 1 },
    .BufferUsage  = DXGI_USAGE_RENDER_TARGET_OUTPUT | DXGI_USAGE_UNORDERED_ACCESS,
    .BufferCount  = 1,
    .Windowed     = TRUE,
    .SwapEffect   = DXGI_SWAP_EFFECT_DISCARD,
};

int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    swapchain_desc.OutputWindow = CreateWindowExA(0,(LPCSTR)0xC018, 0, WS_POPUP | WS_VISIBLE | WS_MAXIMIZE, 0, 0, 0, 0, 0, 0, 0, 0);
    D3D11CreateDeviceAndSwapChain( NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, 0, 0,0, D3D11_SDK_VERSION, (DXGI_SWAP_CHAIN_DESC*)&swapchain_desc, &swapchain, &device, NULL, &context);

    swapchain->GetBuffer(0, IID_PPV_ARGS(&backbuffer));

    device->CreateRenderTargetView(backbuffer, nullptr, &view);

    while(!GetAsyncKeyState(VK_ESCAPE))
    {
        PeekMessageA(0, 0, 0, 0, PM_REMOVE);
        float clear_color[] = {0.392f, 0.584f, 0.929f, 1.f};  
        context->ClearRenderTargetView(view, clear_color);
        swapchain->Present(1, 0);
    }
}