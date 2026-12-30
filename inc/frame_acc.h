#pragma once
#include "render.h"
#include "smol_math.h"
#include "shaders/facc_shader.h"

static ID3D11ComputeShader* facc_cs = nullptr;
static ID3D11Texture2D* facc_tex2d = nullptr; // ze acumulacion bufer
static ID3D11UnorderedAccessView* facc_uav = nullptr;

using namespace TCC;

template<auto& device>
void InitFrameAccumulation() {
	static constexpr int2 RES = {1920, 1080};	
	CreateTexture2D<device, facc_tex2d>(RES, DXGI_FORMAT_R16G16B16A16_FLOAT);
	CreateUAV<device, facc_tex2d, facc_uav>();
	CreateComputeShader<device, facc_cs, g_facc_src>();
}

template<auto& context, auto& screen_tex_srv, auto& constant_buffer>
void DrawFrameAccumulation() {
	context->OMSetRenderTargets(0, nullptr, nullptr);
	context->CSSetConstantBuffers(0, 1, &constant_buffer);
	context->CSSetShaderResources(0, 1, &screen_tex_srv);
	context->CSSetUnorderedAccessViews(0, 1, &facc_uav, nullptr);
	context->CSSetShader(facc_cs, nullptr, 0);
	context->Dispatch(1920 / 8 + 1, 1080 / 8 + 1, 1);
	ID3D11ShaderResourceView* null_srv = nullptr;
	ID3D11UnorderedAccessView* null_uav = nullptr;
	context->CSSetShaderResources(0, 1, &null_srv);
	context->CSSetUnorderedAccessViews(0, 1, &null_uav, nullptr);
}