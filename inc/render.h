#pragma once
#include "lean_windows.h"
#include "d3d11.h"
#include "d3dcompiler.h"
#include "smol_math.h"

namespace TCC
{
	enum class BufferType : u32 {
		Index = 0,
		Vertex,
		Constant
	};

	template <auto& device, auto& buffer>
	void CreateBuffer(BufferType type, u32 size, const void* data = nullptr) {
		u32 bind_flags, cpu_access_flags = 0;
		D3D11_USAGE usage;
		D3D11_SUBRESOURCE_DATA buffer_data;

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
		default: break;
		}

		buffer_data.pSysMem = data;

		D3D11_BUFFER_DESC buffer_desc = {};
		buffer_desc.ByteWidth = size;
		buffer_desc.Usage = usage;
		buffer_desc.BindFlags = bind_flags;
		buffer_desc.CPUAccessFlags = cpu_access_flags;
		buffer_desc.MiscFlags = 0;
		buffer_desc.StructureByteStride = 0;
		device->CreateBuffer(&buffer_desc, data != nullptr ? &buffer_data : nullptr, &buffer);
	}

	template<auto& device, auto& context, auto& swapchain>
	void InitDevice()
	{
		static DXGI_SWAP_CHAIN_DESC swapchain_desc =
		{
			.BufferDesc = {.Width = 1920, .Height = 1080, .Format = DXGI_FORMAT_R8G8B8A8_UNORM },
			.SampleDesc = {.Count = 1 },
			.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT | DXGI_USAGE_UNORDERED_ACCESS,
			.BufferCount = 1,
			.Windowed = TRUE,
			.SwapEffect = DXGI_SWAP_EFFECT_DISCARD,
		};
		swapchain_desc.OutputWindow = CreateWindowExA(0, (LPCSTR)0xC018, 0, WS_POPUP | WS_VISIBLE | WS_MAXIMIZE, 0, 0, 0, 0, 0, 0, 0, 0);
		D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, 0, 0, D3D11_SDK_VERSION, &swapchain_desc, &swapchain, &device, nullptr, &context);
	}

	template<auto& device, auto& texture, auto& dsv, unsigned width, unsigned height>
	void CreateDepthBuffer()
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
	void CreateComputeShader()
	{
		ID3DBlob* blob;
		D3DCompile(src, sizeof(src) - 1, nullptr, nullptr, nullptr, "cs_main", "cs_5_0", 0, 0, &blob, nullptr);
		device->CreateComputeShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
	}

	template<auto& device, auto& input_layout, auto& shader, auto& src>
	void CreateVertexShader()
	{
		ID3DBlob* blob;
		D3DCompile(src, sizeof(src) - 1, nullptr, nullptr, nullptr, "vs_main", "vs_5_0", 0, 0, &blob, nullptr);
		device->CreateVertexShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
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
		device->CreateInputLayout(desc, ARRAYSIZE(desc), blob->GetBufferPointer(), blob->GetBufferSize(), &input_layout);
	}

	template<auto& device, auto& shader, auto& src>
	void CreatePixelShader()
	{
		ID3DBlob* blob;
		D3DCompile(src, sizeof(src) - 1, nullptr, nullptr, nullptr, "ps_main", "ps_5_0", 0, 0, &blob, nullptr);
		device->CreatePixelShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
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
}