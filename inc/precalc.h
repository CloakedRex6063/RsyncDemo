#pragma once
#include "render.h"
#include "smol_math.h"
#include "shaders/precalc_shader.h"

using namespace TCC;

static ID3D11ComputeShader* pc_cs;
static float pc_num_steps = 0.f;

template<auto& device>
void InitPrecalc(float num_steps) {
	pc_num_steps = num_steps;
	CreateComputeShader<device, pc_cs, g_precalc_src>();
}

template <auto& context, auto& swapchain, auto& progress, auto& CBUF_DATAU_PIZDII, auto& CBUFU_VIETII, auto& ECRANU_VIETII_UAV>
void DrawPrecalc() {
	static float init_step = 0.f;
	progress = (++init_step * 2.f) / pc_num_steps;
	UpdateConstantBuffer<context, CBUFU_VIETII>(CBUF_DATAU_PIZDII);

	context->OMSetRenderTargets(0, nullptr, nullptr);
	context->CSSetUnorderedAccessViews(0, 1, &ECRANU_VIETII_UAV, nullptr);
	context->CSSetConstantBuffers(0, 1, &CBUFU_VIETII);
	context->CSSetShader(pc_cs, nullptr, 0);
	context->Dispatch(1920 / 8 + 1, 1080 / 8 + 1, 1);
	ID3D11UnorderedAccessView* NULITATEA_VIETII = nullptr;
	context->CSSetUnorderedAccessViews(0, 1, &NULITATEA_VIETII, nullptr);
	swapchain->Present(1, 0);
}