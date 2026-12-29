#pragma once
#include "render.h"
#include "smol_math.h"
#include "shaders/noisetex_shader.h"
#include "shaders/cloud_shader.h"
#include "shaders/weather_shader.h"

static ID3D11ComputeShader* cloud_noise_cs = nullptr;
static ID3D11ComputeShader* cloud_cs = nullptr;
static ID3D11ComputeShader* weather_cs = nullptr;

static ID3D11Buffer* cloud_cbuf = nullptr;

static ID3D11Texture3D* worley_tex3d = nullptr;
static ID3D11Texture3D* erosion_tex3d = nullptr;
static ID3D11Texture2D* weather_tex2d = nullptr;

static ID3D11ShaderResourceView* worley_srv = nullptr;
static ID3D11ShaderResourceView* erosion_srv = nullptr;
static ID3D11ShaderResourceView* weather_srv = nullptr;

static ID3D11UnorderedAccessView* worley_uav = nullptr;
static ID3D11UnorderedAccessView* weather_uav = nullptr;
static ID3D11UnorderedAccessView* erosion_uav = nullptr;
static ID3D11UnorderedAccessView* null_uavs[2] = {};

struct CloudConstantBuffer {
    float4x4 InverseProj;
    float4x4 InvView;
    float3 CamPos;   float ShadowHeight;
    float3 LightPos; float ShadowStrength;
    float3 BoxMin;   float _p0;
    float3 BoxMax;   float Dusk;
};
static CloudConstantBuffer cloud_cbuf_data;
static_assert(sizeof(CloudConstantBuffer) % (sizeof(float4))  == 0, "To prevent alignment headaches later");

template<auto& device, auto& context>
void InitClouds()
{
    using namespace TCC;

    static constexpr u32 WORLEY_RES = 128;
    static constexpr u32 EROSION_RES = 32;
    static constexpr u32 WEATHER_RES = 512;
    CreateTexture3D<device, worley_tex3d>(uint3(WORLEY_RES), DXGI_FORMAT_R16G16B16A16_FLOAT);
    CreateTexture3D<device, erosion_tex3d>(uint3(EROSION_RES), DXGI_FORMAT_R16G16B16A16_FLOAT);
    CreateTexture2D<device, weather_tex2d>(int2(WEATHER_RES), DXGI_FORMAT_R16G16B16A16_FLOAT);
    CreateSRV<device, worley_tex3d, worley_srv>();
    CreateSRV<device, erosion_tex3d, erosion_srv>();
    CreateSRV<device, weather_tex2d, weather_srv>();
    CreateUAV<device, worley_tex3d, worley_uav>();
    CreateUAV<device, erosion_tex3d, erosion_uav>();
    CreateUAV<device, weather_tex2d, weather_uav>();

    CreateBuffer<device, cloud_cbuf, BufferType::Constant>(sizeof(CloudConstantBuffer));

    CreateComputeShader<device, cloud_noise_cs, g_noisetex_src>();
    CreateComputeShader<device, weather_cs, g_weather_src>();

    ID3D11UnorderedAccessView* uavs[] = {worley_uav, erosion_uav};
    context->CSSetUnorderedAccessViews(0, 2, uavs, nullptr);
    context->CSSetShader(cloud_noise_cs, nullptr, 0);
    context->Dispatch(16, 16, 16);
    context->CSSetUnorderedAccessViews(0, 2, null_uavs, nullptr);
    context->CSSetShader(weather_cs, nullptr, 0);
    context->CSSetUnorderedAccessViews(0, 1, &weather_uav, nullptr);
    context->Dispatch(512 / 8,  512 / 8, 1);
    context->CSSetUnorderedAccessViews(0, 1, null_uavs, nullptr);

    CreateComputeShader<device, cloud_cs, g_cloud_src>();

    cloud_cbuf_data.BoxMin = float3(-2e3f, 30.f, -2e3f);
    cloud_cbuf_data.BoxMax = float3( 2e3f, 75.f, 2e3f);
    cloud_cbuf_data.ShadowHeight = 45.f;
    cloud_cbuf_data.ShadowStrength = 0.95f;
}

template<auto& context>
void UpdateClouds(const Camera& camera, float dusk)
{
    cloud_cbuf_data.Dusk = dusk;
    cloud_cbuf_data.LightPos = normalize(lerp(float3(0.6f, 0.45f, 0.3f), float3(0.1f, 0.15f, -0.66f), dusk));
    cloud_cbuf_data.InverseProj = camera.GetProjectionMatrix().Inverted();
    cloud_cbuf_data.InvView = camera.GetViewMatrix().Inverted();
    cloud_cbuf_data.CamPos = camera.Position;
    TCC::UpdateConstantBuffer<context, cloud_cbuf>(cloud_cbuf_data);
}

template<auto& context, auto& output_uav, auto& depth_srv, auto& sampler_state, auto& constant_buffer>
void DrawClouds()
{
    context->OMSetRenderTargets(0, nullptr, nullptr);
    context->CSSetUnorderedAccessViews(0, 1, &output_uav, nullptr);
    ID3D11ShaderResourceView* srv_arr[] = {depth_srv, worley_srv, erosion_srv, weather_srv};
    context->CSSetShaderResources(0, 4, srv_arr);
    context->CSSetSamplers(0, 1, &sampler_state);
    context->CSSetShader(cloud_cs, nullptr, 0);
    context->Dispatch(1920 / 8 + 1, 1080 / 8 + 1, 1);
    ID3D11ShaderResourceView* view = nullptr;
    context->CSSetShaderResources(0, 1, &view);
    context->CSSetUnorderedAccessViews(0, 1, null_uavs, nullptr);
}
