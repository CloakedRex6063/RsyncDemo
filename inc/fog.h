#pragma once
#include "render.h"
#include "clouds.h"
#include "shaders/fog_shader.h"

static ID3D11ComputeShader* fog_cs = nullptr;

template<auto& device>
void InitFog()
{
    TCC::CreateComputeShader<device, fog_cs, g_fog_src>();
}

template<auto& context, auto& output_uav, auto& depth_srv, auto& sampler_state, auto& constant_buffer>
void DrawFog()
{
    context->OMSetRenderTargets(0, nullptr, nullptr);
    ID3D11Buffer* fog_cbufs[] = {constant_buffer, cloud_cbuf};
    context->CSSetConstantBuffers(0, 2, fog_cbufs);
    context->CSSetUnorderedAccessViews(0, 1, &output_uav, nullptr);
    ID3D11ShaderResourceView* srv_arr[] = {depth_srv, weather_srv};
    context->CSSetShaderResources(0, 2, srv_arr);
    context->CSSetSamplers(0, 1, &sampler_state);
    context->CSSetShader(fog_cs, nullptr, 0);
    context->Dispatch(1920 / 8, 1080 / 8, 1);
    ID3D11ShaderResourceView* null_srv = nullptr;
    context->CSSetShaderResources(0, 1, &null_srv);
    context->CSSetUnorderedAccessViews(0, 1, null_uavs, nullptr);
}