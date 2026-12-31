#pragma once
#include "render.h"
#include "shaders/tonemap_shader.h"

static ID3D11ComputeShader* tonemap_cs = nullptr;

template<auto& device>
void InitTonemap()
{
    TCC::CreateComputeShader<device, tonemap_cs, g_tonemap_src>();
}

template<auto& context, auto& output_uav, auto& input_srv>
void DrawTonemap()
{
    context->CSSetUnorderedAccessViews(0, 1, &output_uav, nullptr);
    context->CSSetShader(tonemap_cs, nullptr, 0);
    context->CSSetShaderResources(0, 1, &input_srv);
    context->Dispatch(1920 / 8, 1080 / 8, 1);
}