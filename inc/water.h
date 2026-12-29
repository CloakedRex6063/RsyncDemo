#pragma once
#include "render.h"
#include "mesh.h"
#include "smol_math.h"
#include "shaders/water_shader.h"

struct WaterCBuf {
	float4x4 PlaneModel;
    float4x4 InvTransposedPlaneModel;
    // vertex shader part
    float VtxFreq;
    float VtxAmp;
    float VtxInitialSpeed;
    float VtxSeed;
    float VtxMaxPeak;
    float VtxPeakOffset;
    float VtxDrag;
    float VtxHeight;
    float VtxSpeedRamp;
    float VtxSeedIter;
    // pixel shader part
    float PxFreq;
    float PxAmp;
    float PxInitialSpeed;
    float PxSeed;
    float PxMaxPeak;
    float PxPeakOffset;
    float PxDrag;
    float PxHeight;
    float PxSpeedRamp;
    float PxSeedIter;
    int   WaveCount;

    float3 helloalignmentmotherfucker;
};
static_assert(sizeof(WaterCBuf) % (sizeof(float4))  == 0, "To prevent alignment headaches later");

static WaterCBuf cbuf_data;
static Mesh s_plane;
static ID3D11InputLayout* il = nullptr;
static ID3D11VertexShader* water_vs = nullptr;
static ID3D11PixelShader* water_ps = nullptr;
static ID3D11Buffer* water_vbuf = nullptr;
static ID3D11Buffer* water_ibuf = nullptr;
static ID3D11Buffer* water_cbuf = nullptr;

using namespace TCC;

template <auto& device>
void InitWater() {
    static constexpr uint2 PLANE_SIZE = {64, 64};
	GeneratePlane(PLANE_SIZE, &s_plane);

    CreateBuffer<device, water_vbuf, BufferType::Vertex>(s_plane.vertex_count * sizeof(Vertex), s_plane.verts);
    CreateBuffer<device, water_ibuf, BufferType::Index>(s_plane.index_count * sizeof(u32), s_plane.indices);
    CreateBuffer<device, water_cbuf, BufferType::Constant>(sizeof(WaterCBuf));

    CreateVertexShader<device, il, water_vs, g_water_src>();
    CreatePixelShader<device, water_ps, g_water_src>();

    cbuf_data.PlaneModel.SetIdentity();

    cbuf_data.VtxFreq          = 1.f;  
    cbuf_data.VtxAmp           = 1.f;
    cbuf_data.VtxInitialSpeed  = 2.f;
    cbuf_data.VtxSeed          = 4.f;
    cbuf_data.VtxMaxPeak       = 1.2f;
    cbuf_data.VtxPeakOffset    = 1.14f;
    cbuf_data.VtxDrag          = .5f;
    cbuf_data.VtxHeight        = 1.48f;
    cbuf_data.VtxSpeedRamp     = 1.07f;
    cbuf_data.VtxSeedIter      = 4.3f;

    cbuf_data.PxFreq           = cbuf_data.VtxFreq;
    cbuf_data.PxAmp            = cbuf_data.VtxAmp;
    cbuf_data.PxInitialSpeed   = cbuf_data.VtxInitialSpeed;
    cbuf_data.PxSeed           = cbuf_data.VtxSeed;
    cbuf_data.PxMaxPeak        = 1.f; 
    cbuf_data.PxPeakOffset     = 1.14f;
    cbuf_data.PxDrag           = .5f;
    cbuf_data.PxHeight         = 1.34f;
    cbuf_data.PxSpeedRamp      = 1.07f;
    cbuf_data.PxSeedIter       = 4.3f;

    cbuf_data.WaveCount        = 32;
}

template<auto& context>
void UpdateWater() {
    cbuf_data.PlaneModel = float4x4::Translation(float3(0.f, 5.f, 0.f));
    cbuf_data.InvTransposedPlaneModel = cbuf_data.PlaneModel.Inverted().Transposed();
    UpdateConstantBuffer<context, water_cbuf>(cbuf_data);
}

template <auto& context, auto& general_cbuf>
void DrawWater() {
    context->IASetInputLayout(il);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    static constexpr UINT stride = sizeof(Vertex);
    static constexpr UINT offset = 0;
    context->IASetVertexBuffers(0, 1, &water_vbuf, &stride, &offset);
    context->IASetIndexBuffer(water_ibuf, DXGI_FORMAT_R32_UINT, 0);
    ID3D11Buffer* cbufs[] = {water_cbuf};
    context->VSSetShader(water_vs, nullptr, 0);
    context->PSSetShader(water_ps, nullptr, 0);
    context->VSSetConstantBuffers(2, 1, cbufs);
    context->PSSetConstantBuffers(2, 1, cbufs);
    context->DrawIndexed(s_plane.index_count, 0, 0);
}