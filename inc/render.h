#pragma once
#include "lean_windows.h"
#include "d3d11.h"
#include "d3dcompiler.h"
#include "smol_math.h"
#if _DEBUG
#include "stdio.h"
#endif

namespace TCC
{
	enum class BufferType : u32 {
		Index = 0,
		Vertex,
		Constant,
		Indirect,
		Structured,
	};

	template <auto& device, auto& buffer, BufferType type>
	void CreateBuffer(size_t size, const void* data = nullptr, uint stride = 0) {
		u32 bind_flags, cpu_access_flags = 0, misc_flags = 0;
		D3D11_USAGE usage;
	
		D3D11_SUBRESOURCE_DATA buffer_data = {};

		switch(type) {
		case BufferType::Index: {
			usage = D3D11_USAGE_IMMUTABLE;
			bind_flags = D3D11_BIND_INDEX_BUFFER;
		} break;
		case BufferType::Vertex: {
			usage = D3D11_USAGE_IMMUTABLE;
			bind_flags = D3D11_BIND_VERTEX_BUFFER;
		} break;
		case BufferType::Constant: {
			usage = D3D11_USAGE_DYNAMIC;
			bind_flags = D3D11_BIND_CONSTANT_BUFFER;
			cpu_access_flags = D3D11_CPU_ACCESS_WRITE;
		} break;
		case BufferType::Indirect: {
			usage = D3D11_USAGE_DEFAULT;
			bind_flags = D3D11_BIND_UNORDERED_ACCESS;
			misc_flags = D3D11_RESOURCE_MISC_DRAWINDIRECT_ARGS;
		} break;
		case BufferType::Structured: {
			usage = D3D11_USAGE_DEFAULT;
			bind_flags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS;
			misc_flags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
		} break;
		default: break;
		}

		buffer_data.pSysMem = data;

		D3D11_BUFFER_DESC buffer_desc = {
			.ByteWidth = (UINT)size,
			.Usage = usage,
			.BindFlags = bind_flags,
			.CPUAccessFlags = cpu_access_flags,
			.MiscFlags = misc_flags,
			.StructureByteStride = stride,
		};

		device->CreateBuffer(&buffer_desc, data != nullptr ? &buffer_data : nullptr, &buffer);
	}

	template<auto& device, auto& context, auto& swapchain>
	void InitDevice()
	{
		static DXGI_SWAP_CHAIN_DESC swapchain_desc =
		{
			.BufferDesc = { .Width = 1920, .Height = 1080, .Format = DXGI_FORMAT_R8G8B8A8_UNORM },
			.SampleDesc = { .Count = 1 },
			.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT | DXGI_USAGE_UNORDERED_ACCESS,
			.BufferCount = 1,
			.Windowed = TRUE,
			.SwapEffect = DXGI_SWAP_EFFECT_DISCARD,
		};
		swapchain_desc.OutputWindow = CreateWindowExA(0, (LPCSTR)0xC018, 0, WS_POPUP | WS_VISIBLE | WS_MAXIMIZE, 0, 0, 0, 0, 0, 0, 0, 0);
		uint flags = 0;
		#ifdef _DEBUG
		flags = D3D11_CREATE_DEVICE_DEBUG;
		#endif
		D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags, 0, 0, D3D11_SDK_VERSION, &swapchain_desc, &swapchain, &device, nullptr, &context);
	}

	template<auto& device, auto& texture, auto& dsv, auto& srv, unsigned width, unsigned height>
	void CreateDepthBuffer()
	{
		static D3D11_TEXTURE2D_DESC depth_desc
		{
			.Width = width,
			.Height = height,
			.MipLevels = 1,
			.ArraySize = 1,
			.Format = DXGI_FORMAT_R32_TYPELESS,
			.SampleDesc = {1, 0},
			.Usage = D3D11_USAGE_DEFAULT,
			.BindFlags = D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE,
		};
		device->CreateTexture2D(&depth_desc, nullptr, &texture);
		static D3D11_DEPTH_STENCIL_VIEW_DESC dsv_desc{};
		dsv_desc.Format = DXGI_FORMAT_D32_FLOAT;
		dsv_desc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
		device->CreateDepthStencilView(texture, &dsv_desc, &dsv);
		static D3D11_SHADER_RESOURCE_VIEW_DESC srv_desc{};
		srv_desc.Format = DXGI_FORMAT_R32_FLOAT;
		srv_desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
		srv_desc.Texture2D.MipLevels = 1;
		device->CreateShaderResourceView(texture, &srv_desc, &srv);
	}

	template<auto& device, auto& shader, auto& src, const D3D_SHADER_MACRO* macros = nullptr>
	void CreateComputeShader()
	{
	    ID3DBlob* blob;
#ifndef _DEBUG
	    D3DCompile(src, sizeof(src) - 1, nullptr, macros, nullptr, "cs_main", "cs_5_0", 0, 0, &blob, nullptr);
	    device->CreateComputeShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
#else
    ID3DBlob* e = nullptr;
    HRESULT hr = D3DCompile(src, sizeof(src) - 1, nullptr, macros, nullptr, "cs_main", "cs_5_0", D3D10_SHADER_DEBUG, 0u, &blob, &e);
    if (FAILED(hr)) {
        char message[4096];
        sprintf(message, "unknown compiler error");
        if (e != NULL) sprintf(message, "%s", (char*)e->GetBufferPointer());
        MessageBoxA(nullptr, message, "Shader Error", MB_OK);
    }
    else {
        device->CreateComputeShader((DWORD*)blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
    }
    if (e) e->Release();
#endif
	}

	template<auto& device, auto& input_layout, auto& shader, auto& src, bool quad = false>
	void CreateVertexShader()
	{
		ID3DBlob* blob;
#ifndef _DEBUG
	    D3DCompile(src, sizeof(src) - 1, nullptr, nullptr, nullptr, "vs_main", "vs_5_0", 0, 0, &blob, nullptr);
	    device->CreateVertexShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
#else
    ID3DBlob* e = nullptr;
    HRESULT hr = D3DCompile(src, sizeof(src) - 1, nullptr, nullptr, nullptr, "vs_main", "vs_5_0", D3D10_SHADER_DEBUG, 0u, &blob, &e);
    if (FAILED(hr)) {
        char message[4096];
        sprintf(message, "unknown compiler error");
        if (e != NULL) sprintf(message, "%s", (char*)e->GetBufferPointer());
        MessageBoxA(nullptr, message, "Shader Error", MB_OK);
    }
    else {
        device->CreateVertexShader((DWORD*)blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
    }
    if (e) e->Release();
#endif
		static D3D11_INPUT_ELEMENT_DESC desc[] = {
			{
				"POS", 0,
				DXGI_FORMAT_R32G32B32_FLOAT,
				0, 0,
				D3D11_INPUT_PER_VERTEX_DATA, 0
			},
			{
				"NRM", 0,
				DXGI_FORMAT_R32G32B32_FLOAT,
				0, 12,
				D3D11_INPUT_PER_VERTEX_DATA, 0
			}
		};
		static D3D11_INPUT_ELEMENT_DESC quad_desc[] = {
			{
				"POS", 0,
				DXGI_FORMAT_R32G32_FLOAT,
				0, 0,
				D3D11_INPUT_PER_VERTEX_DATA, 0
			},
			{
				"TEX", 0,
				DXGI_FORMAT_R32G32_FLOAT,
				0, 8,
				D3D11_INPUT_PER_VERTEX_DATA, 0
			}
		};
		device->CreateInputLayout(!quad ? desc : quad_desc, ARRAYSIZE(!quad ? desc : quad_desc), blob->GetBufferPointer(), blob->GetBufferSize(), &input_layout);
	}

	template<auto& device, auto& shader, auto& src>
	void CreateVertexShader(const D3D_SHADER_MACRO* macros = nullptr)
	{
		ID3DBlob* blob;
#ifndef _DEBUG
	    D3DCompile(src, sizeof(src) - 1, nullptr, macros, nullptr, "vs_main", "vs_5_0", 0, 0, &blob, nullptr);
	    device->CreateVertexShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
#else
    ID3DBlob* e = nullptr;
    HRESULT hr = D3DCompile(src, sizeof(src) - 1, nullptr, macros, nullptr, "vs_main", "vs_5_0", D3D10_SHADER_DEBUG, 0u, &blob, &e);
    if (FAILED(hr)) {
        char message[4096];
        sprintf(message, "unknown compiler error");
        if (e != NULL) sprintf(message, "%s", (char*)e->GetBufferPointer());
        MessageBoxA(nullptr, message, "Shader Error", MB_OK);
    }
    else {
        device->CreateVertexShader((DWORD*)blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
    }
    if (e) e->Release();
#endif
		device->CreateVertexShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
	}

	template<auto& device, auto& shader, auto& src>
	void CreatePixelShader()
	{
		ID3DBlob* blob;
#ifndef _DEBUG
	    D3DCompile(src, sizeof(src) - 1, nullptr, nullptr, nullptr, "ps_main", "ps_5_0", 0, 0, &blob, nullptr);
	    device->CreatePixelShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
#else
    ID3DBlob* e = nullptr;
    HRESULT hr = D3DCompile(src, sizeof(src) - 1, nullptr, nullptr, nullptr, "ps_main", "ps_5_0", D3D10_SHADER_DEBUG, 0u, &blob, &e);
    if (FAILED(hr)) {
        char message[4096];
        sprintf(message, "unknown compiler error");
        if (e != NULL) sprintf(message, "%s", (char*)e->GetBufferPointer());
        MessageBoxA(nullptr, message, "Shader Error", MB_OK);
    }
    else {
        device->CreatePixelShader((DWORD*)blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
    }
    if (e) e->Release();
#endif
	}

	template<auto& context, auto& buffer, typename T>
	void UpdateConstantBuffer(const T& data)
	{
		static D3D11_MAPPED_SUBRESOURCE constant_subresource{};
		if (SUCCEEDED(context->Map(buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &constant_subresource)))
		{
			memcpy(constant_subresource.pData, &data, sizeof(T));
			context->Unmap(buffer, 0);
		}
	}

	template<auto& device, auto& rasterizer_state>
	void CreateRasterizerState() {
		D3D11_RASTERIZER_DESC rsd = {};
		rsd.AntialiasedLineEnable = false;
		rsd.DepthBias = 0;
		rsd.DepthBiasClamp = 0.f;
		rsd.DepthClipEnable = true;
		rsd.FrontCounterClockwise = true;
		rsd.MultisampleEnable = false;
		rsd.ScissorEnable = false;
		rsd.SlopeScaledDepthBias = 0.f;
		rsd.FillMode = D3D11_FILL_SOLID;
		rsd.CullMode = D3D11_CULL_NONE;
		device->CreateRasterizerState(&rsd, &rasterizer_state);
	}

	template<auto& device, auto& depth_stencil_state>
	void CreateDepthStencilState() {
		D3D11_DEPTH_STENCIL_DESC desc = {};
		desc.DepthEnable = TRUE;
		desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
		desc.DepthFunc = D3D11_COMPARISON_LESS;
		device->CreateDepthStencilState(&desc, &depth_stencil_state);
	}

	template<auto& device, auto& texture2d>
	void CreateTexture2D(const int2& res, DXGI_FORMAT format, const void* texture_data = nullptr) {
		D3D11_TEXTURE2D_DESC desc
		{
			.Width = (u32)res.x,
			.Height = (u32)res.y,
			.MipLevels = 1,
			.ArraySize = 1,
			.Format = format,
			.SampleDesc = {1, 0},
			.Usage = D3D11_USAGE_DEFAULT,
		        // TODO: Allen idk if I can just put this RENDER_TARGET on every texture... :)
			.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_UNORDERED_ACCESS | D3D11_BIND_SHADER_RESOURCE,
		};
		D3D11_SUBRESOURCE_DATA subresource;
		subresource.SysMemPitch = format == DXGI_FORMAT_R16G16B16A16_FLOAT ? res.x * 8 : res.x * 4;
		subresource.pSysMem = texture_data;

		device->CreateTexture2D(&desc, texture_data ? &subresource : nullptr, &texture2d);
	}

	template<auto& device, auto& texture3d>
    void CreateTexture3D(const uint3& res, DXGI_FORMAT format, const void* texture_data = nullptr) {
        D3D11_TEXTURE3D_DESC desc {
            .Width = res.x,
            .Height = res.y,
            .Depth = res.z,
			.MipLevels = 1,
            .Format = format,
            .Usage = D3D11_USAGE_DEFAULT,
            .BindFlags =  D3D11_BIND_UNORDERED_ACCESS | D3D11_BIND_SHADER_RESOURCE
        };

        D3D11_SUBRESOURCE_DATA subresource;
        subresource.SysMemPitch = res.x * 8;
        subresource.SysMemSlicePitch = res.x * res.y * 8;
        subresource.pSysMem = texture_data;
        
        device->CreateTexture3D(&desc, texture_data ? &subresource : nullptr, &texture3d);
    }

	template <auto& device, auto& resource, auto& srv>
	void CreateSRV() {
		device->CreateShaderResourceView(resource, nullptr, &srv);
	}

	template <auto& device, auto& res, auto& uav, D3D11_UNORDERED_ACCESS_VIEW_DESC* desc = nullptr>
	void CreateUAV() {
		device->CreateUnorderedAccessView(res, desc, &uav);
	}

	template <auto& device, auto& res, auto& rtv, D3D11_RENDER_TARGET_VIEW_DESC* desc = nullptr>
	void CreateRTV() {
		device->CreateRenderTargetView(res, desc, &rtv);
	}

	template <auto& device, auto& sampler_state, D3D11_TEXTURE_ADDRESS_MODE address = D3D11_TEXTURE_ADDRESS_WRAP>
	void CreateSamplerState() {
		D3D11_SAMPLER_DESC desc = {};
		desc.Filter = D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT;
		desc.AddressU = address;
		desc.AddressV = address;
		desc.AddressW = address;
		device->CreateSamplerState(&desc, &sampler_state);
	}
	
	template <auto& device, auto& blend_state>
	void CreateBlendState() {
		D3D11_BLEND_DESC blend_desc = {};
		blend_desc.RenderTarget[0].BlendEnable = TRUE;
		blend_desc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
		blend_desc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
		blend_desc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
		blend_desc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
		blend_desc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
		blend_desc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
		blend_desc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
		device->CreateBlendState(&blend_desc, &blend_state);
	}
}