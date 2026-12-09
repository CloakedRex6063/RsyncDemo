#define WIN32_LEAN_AND_MEAN
#include "windows.h"
#include "d3d11.h"
#include "d3dcompiler.h"
#include "smol_math.h"
#include "shaders/test_shader.h"

ID3D11Device* device = nullptr;
ID3D11DeviceContext* context = nullptr;
IDXGISwapChain* swapchain = nullptr;
ID3D11Texture2D* backbuffer = nullptr;
ID3D11ComputeShader* cs = nullptr;
ID3D11UnorderedAccessView* uav = nullptr;  
ID3D11Buffer* constant_buffer = nullptr;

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

struct ConstantBuffer
{
    float4 clear_color = {0.392f, 0.584f, 0.929f, 1.f};
} constant_buffer_data;
static_assert(sizeof(ConstantBuffer) % (sizeof(float4))  == 0, "To prevent alignment headaches later");

static D3D11_BUFFER_DESC constant_buffer_desc
{
    .ByteWidth = sizeof(ConstantBuffer),
    .Usage = D3D11_USAGE_DYNAMIC,
    .BindFlags = D3D11_BIND_CONSTANT_BUFFER,
    .CPUAccessFlags = D3D11_CPU_ACCESS_WRITE,
    .StructureByteStride = 0,
};

static D3D11_MAPPED_SUBRESOURCE constant_subresource
{

};

int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    swapchain_desc.OutputWindow = CreateWindowExA(0,(LPCSTR)0xC018, 0, WS_POPUP | WS_VISIBLE | WS_MAXIMIZE, 0, 0, 0, 0, 0, 0, 0, 0);
    D3D11CreateDeviceAndSwapChain( nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, 0,0, D3D11_SDK_VERSION, (DXGI_SWAP_CHAIN_DESC*)&swapchain_desc, &swapchain, &device, nullptr, &context);

    swapchain->GetBuffer(0, IID_PPV_ARGS(&backbuffer));

    ID3DBlob* blob = nullptr;
    D3DCompile(g_test_src, sizeof(g_test_src) - 1, nullptr, nullptr, nullptr, "main", "cs_5_0", 0, 0, &blob, nullptr);
    device->CreateComputeShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &cs);
    device->CreateBuffer(&constant_buffer_desc, nullptr, &constant_buffer);
    device->CreateUnorderedAccessView(backbuffer, nullptr, &uav);

    while(!GetAsyncKeyState(VK_ESCAPE))
    {
        PeekMessageA(0, 0, 0, 0, PM_REMOVE);  

        if(SUCCEEDED(context->Map(constant_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &constant_subresource)))
        {
            memcpy(constant_subresource.pData, &constant_buffer_data, sizeof(ConstantBuffer));
            context->Unmap(constant_buffer, 0);
        }

        context->CSSetShader(cs, nullptr, 0);
        context->CSSetUnorderedAccessViews(0, 1, &uav, nullptr);
        context->CSSetConstantBuffers(0, 1, &constant_buffer);
        context->Dispatch(1280/8, 720/8, 1);

        swapchain->Present(1, 0);
    }
}