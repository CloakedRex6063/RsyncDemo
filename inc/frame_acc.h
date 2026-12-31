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

// SMOL_TODO: the accumulation buffer needs to be initialized... copyresource doesnt work here tho
//			  alin pls help!
template<auto& context, auto& out_uav, auto& constant_buffer>
void DrawFrameAccumulation() {
	context->OMSetRenderTargets(0, nullptr, nullptr);
	ID3D11UnorderedAccessView* facc_uavs[] = {out_uav, facc_uav};
	context->CSSetUnorderedAccessViews(0, 2, facc_uavs, nullptr);
	context->CSSetConstantBuffers(0, 1, &constant_buffer);
	context->CSSetShader(facc_cs, nullptr, 0);
	context->Dispatch(1920 / 8 + 1, 1080 / 8 + 1, 1);
	ID3D11UnorderedAccessView* esti_o_nulitate[] = {nullptr, nullptr};
	context->CSSetUnorderedAccessViews(0, 2, esti_o_nulitate, nullptr);
}