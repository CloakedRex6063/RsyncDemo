#pragma once
#include "render.h"
#include "smol_math.h"
#include "shaders/fxaa_shader.h"

static ID3D11ComputeShader* fxaa_cs = nullptr;

static ID3D11Texture2D* fxaa_tex2d = nullptr;
static ID3D11ShaderResourceView* fxaa_srv = nullptr;
static ID3D11SamplerState* fxaa_sampler = nullptr;

template<auto& device>
void InitFXAA()
{
    using namespace TCC;

    static constexpr int2 FXAA_RES = {1920, 1080};
    CreateTexture2D<device, fxaa_tex2d>(FXAA_RES, DXGI_FORMAT_R8G8B8A8_UNORM);
    CreateSRV<device, fxaa_tex2d, fxaa_srv>();
    CreateSamplerState<device, fxaa_sampler, D3D11_TEXTURE_ADDRESS_CLAMP>();
    CreateComputeShader<device, fxaa_cs, g_fxaa_src>();
}

template<auto& context, auto& backbuffer, auto& output_uav>
void DrawFXAA()
{
    context->OMSetRenderTargets(0, nullptr, nullptr);
    context->CopyResource(fxaa_tex2d, backbuffer);
    context->CSSetUnorderedAccessViews(0, 1, &output_uav, nullptr);
    context->CSSetShaderResources(0, 1, &fxaa_srv);
    context->CSSetSamplers(0, 1, &fxaa_sampler);
    context->CSSetShader(fxaa_cs, nullptr, 0);
    context->Dispatch(1920 / 8, 1080 / 8, 1);
    ID3D11UnorderedAccessView* null_uav = nullptr;
    context->CSSetUnorderedAccessViews(0, 1, &null_uav, nullptr);
}
