#pragma once
#include "render.h"
#include "smol_math.h"
#include "mesh.h"
#include "shaders/cube_shader.h"

static ID3D11VertexShader* vs = nullptr;
static ID3D11PixelShader* ps = nullptr;

static ID3D11Buffer* vbuf = nullptr;
static ID3D11Buffer* ibuf = nullptr;
static ID3D11InputLayout* input_layout = nullptr;

static Mesh s_sphere;

static float torus_sdf(float3 p) {
    float2 t = float2(1.5f, 0.25f);
    float length_bs = length(float2(p.x, p.z));
    float2 q = float2(length_bs - t.x, p.y);
    return length(q) - t.y;
}

template<auto& device>
void InitMesh()
{
    using namespace TCC;

    GenerateMesh(36, 0.15f, float3(-3.f, -3.f, -3.f), torus_sdf, &s_sphere);

    CreateBuffer<device, vbuf, BufferType::Vertex>(s_sphere.vertex_count * sizeof(Vertex), s_sphere.verts);
    CreateBuffer<device, ibuf, BufferType::Index>(s_sphere.index_count * sizeof(u32), s_sphere.indices);

    CreateVertexShader<device, input_layout, vs, g_cube_src>();
    CreatePixelShader<device, ps, g_cube_src>();
}

template<auto& context>
void DrawMesh()
{
    context->IASetInputLayout(input_layout);
    static constexpr UINT stride = sizeof(Vertex);
    static constexpr UINT offset = 0;
    context->IASetVertexBuffers(0, 1, &vbuf, &stride, &offset);
    context->IASetIndexBuffer(ibuf, DXGI_FORMAT_R32_UINT, 0);

    context->VSSetShader(vs, nullptr, 0);
    context->PSSetShader(ps, nullptr, 0);

    // draw yo shit here
    context->DrawIndexed(s_sphere.index_count, 0, 0);
}
