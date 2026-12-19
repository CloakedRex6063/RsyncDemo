#pragma once
#include "lean_windows.h"
#include "d3d11.h"
#include "d3dcompiler.h"
#include "smol_math.h"

namespace TCC
{
    template<auto& device, auto& context, auto& swapchain>
    S_INL void InitDevice()
    {
        static DXGI_SWAP_CHAIN_DESC swapchain_desc =
        {
            .BufferDesc = { .Width = 1280, .Height = 720, .Format = DXGI_FORMAT_R8G8B8A8_UNORM },
            .SampleDesc = { .Count = 1 },
            .BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT | DXGI_USAGE_UNORDERED_ACCESS,
            .BufferCount = 1,
            .Windowed = TRUE,
            .SwapEffect = DXGI_SWAP_EFFECT_DISCARD,
        };
        swapchain_desc.OutputWindow = CreateWindowExA(0,(LPCSTR)0xC018, 0, WS_POPUP | WS_VISIBLE | WS_MAXIMIZE, 0, 0, 0, 0, 0, 0, 0, 0);
        D3D11CreateDeviceAndSwapChain( nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, 0,0, D3D11_SDK_VERSION, &swapchain_desc, &swapchain, &device, nullptr, &context);
    }

    template<auto& device, auto& buffer, unsigned size>
    S_INL void CreateConstantBuffer()
    {
        static D3D11_BUFFER_DESC constant_buffer_desc =
        {
            .ByteWidth = size,
            .Usage = D3D11_USAGE_DYNAMIC,
            .BindFlags = D3D11_BIND_CONSTANT_BUFFER,
            .CPUAccessFlags = D3D11_CPU_ACCESS_WRITE,
        };
        device->CreateBuffer(&constant_buffer_desc, nullptr, &buffer);
    }

    template<auto& device, auto& texture, auto& dsv, unsigned width, unsigned height>
    S_INL void CreateDepthBuffer()
    {
        static D3D11_TEXTURE2D_DESC depth_desc
        {
            .Width = width,
            .Height = height,
            .MipLevels = 1,
            .ArraySize = 1,
            .Format = DXGI_FORMAT_D32_FLOAT,
            .SampleDesc = {1, 0},
            .Usage = D3D11_USAGE_DEFAULT,
            .BindFlags = D3D11_BIND_DEPTH_STENCIL,
        };
        device->CreateTexture2D(&depth_desc, nullptr, &texture);
        device->CreateDepthStencilView(texture, nullptr, &dsv);
    }

    template<auto& device, auto& shader, auto& src>
    S_INL void CreateComputeShader()
    {
        ID3DBlob* blob;
        D3DCompile(src, sizeof(src) - 1, nullptr, nullptr, nullptr, "cs_main", "cs_5_0", 0, 0, &blob, nullptr);
        device->CreateComputeShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
    }

    template<auto& device, auto& shader, auto& src>
    S_INL void CreateVertexShader()
    {
        ID3DBlob* blob;
        D3DCompile(src, sizeof(src) - 1, nullptr, nullptr, nullptr, "vs_main", "vs_5_0", 0, 0, &blob, nullptr);
        device->CreateVertexShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
    }

    template<auto& device, auto& shader, auto& src>
    S_INL void CreatePixelShader()
    {
        ID3DBlob* blob;
        D3DCompile(src, sizeof(src) - 1, nullptr, nullptr, nullptr, "ps_main", "ps_5_0", 0, 0, &blob, nullptr);
        device->CreatePixelShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
    }

    template<auto& context, auto& buffer, typename T>
    S_INL void UpdateConstantBuffer(const T& data)
    {
        static D3D11_MAPPED_SUBRESOURCE constant_subresource{};
        if(SUCCEEDED(context->Map(buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &constant_subresource)))
        {
            memcpy(constant_subresource.pData, &data, sizeof(T));
            context->Unmap(buffer, 0);
        }
    }
}