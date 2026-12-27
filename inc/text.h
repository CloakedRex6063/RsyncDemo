#pragma once
#include "render.h"
#include "smol_math.h"
#include "texture.h"
#include "shaders/texquad_shader.h"

static ID3D11VertexShader* quad_vs = nullptr;
static ID3D11PixelShader* quad_ps = nullptr;

static ID3D11Buffer* quad_vbuf = nullptr;
static ID3D11InputLayout* q_input_layout = nullptr;

static ID3D11Texture2D* test_tex2d = nullptr;
static ID3D11ShaderResourceView* test_srv = nullptr;

static float quad_vertices[] = { // x, y, u, v
    -0.5f,  0.5f, 0.f, 0.f,
    0.5f, -0.5f, 1.f, 1.f,
    -0.5f, -0.5f, 0.f, 1.f,
    -0.5f,  0.5f, 0.f, 0.f,
    0.5f,  0.5f, 1.f, 0.f,
    0.5f, -0.5f, 1.f, 1.f
};
static u32 quad_stride = 4 * sizeof(float);
static u32 quad_num_verts = sizeof(quad_vertices) / quad_stride;

template<auto& device>
void InitText()
{
    using namespace TCC;

    static constexpr int2 TEXT_RES = {512, 256};
    static constexpr int2 TEXT_POS = {32, 32};
    static constexpr u32 TEXT_SIZE = 72;
    u8* text_mem = new u8[TEXT_RES.x * TEXT_RES.y * 4];
    GenerateText(TEXT_RES, TEXT_POS, TEXT_SIZE, "bullshit", text_mem);
    CreateTexture2D<device, test_tex2d>(TEXT_RES, DXGI_FORMAT_R8G8B8A8_UNORM, text_mem);
    CreateSRV<device, test_tex2d, test_srv>();
    delete[] text_mem;

    CreateBuffer<device, quad_vbuf, BufferType::Vertex>(sizeof(quad_vertices), quad_vertices);
    CreateVertexShader<device, q_input_layout, quad_vs, g_texquad_src, true>(); // bool is for quad
    CreatePixelShader<device, quad_ps, g_texquad_src>();
}

template<auto& context, auto& rtv, auto& dsv, auto& sampler_state>
void DrawTextQuad()
{
    static constexpr UINT offset = 0;
    context->IASetInputLayout(q_input_layout);
    context->OMSetRenderTargets(1, &rtv, dsv);
    context->VSSetShader(quad_vs, nullptr, 0);
    context->PSSetShader(quad_ps, nullptr, 0);
    context->PSSetShaderResources(0, 1, &test_srv);
    context->PSSetSamplers(0, 1, &sampler_state);
    context->IASetVertexBuffers(0, 1, &quad_vbuf, &quad_stride, &offset);
    context->Draw(quad_num_verts, 0);
}
