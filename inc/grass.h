#pragma once
#include "render.h"
#include "smol_math.h"
#include "shaders/grass_shader.h"

static ID3D11VertexShader* grass_vs = nullptr;
static ID3D11VertexShader* grass_far_vs = nullptr;
static ID3D11PixelShader* grass_ps = nullptr;
static ID3D11ComputeShader* grass_cs = nullptr;
static ID3D11VertexShader* ground_vs = nullptr;
static ID3D11PixelShader* ground_ps = nullptr;

static ID3D11Buffer* indirect_grass_buffer = nullptr;
static ID3D11Buffer* visible_chunks_buffer = nullptr;
static ID3D11Buffer* visible_far_chunks_buffer = nullptr;
static ID3D11Buffer* grass_index_buffer = nullptr;

static ID3D11ShaderResourceView* visible_chunks_srv = nullptr;
static ID3D11ShaderResourceView* visible_far_chunks_srv = nullptr;

static ID3D11UnorderedAccessView* visible_chunks_uav = nullptr;
static ID3D11UnorderedAccessView* visible_far_chunks_uav = nullptr;

struct DrawIndexedIndirectArgs
{
    uint index_count;
    uint instance_count;
    uint start_index;
    int base_vertex;
    uint start_instance;
};

static constexpr u8 blade_indices[] = {
    0, 1, 2,   2, 1, 3,
    2, 3, 4,   4, 3, 5,
    4, 5, 6,   6, 5, 7,
    6, 7, 8,   8, 7, 9,
    8, 9, 10, 
};

// Blades in one patch
static constexpr u32 blades = 1024;
static constexpr u32 min_blades = 64;
// Hack for draw indirect count, by dividing the patch into chunks
// where each "chunk" is a seperate instance
// so if u only need to do say 128 blades
// 2 instances are drawn as 64 blades each
// could technically do one blade per instance, 
// but low vertex counts are terrible for occupancy
static constexpr u32 blade_chunk = 64;
static constexpr u32 grid_size = 128;
static constexpr u32 grass_groups = (grid_size + 32 - 1) / 32; // 32 = cs dispatch width
static constexpr u32 blade_verts = 11;
static constexpr u32 blade_index_count = 27;
static constexpr u32 far_blade_verts = 5;
static constexpr u32 far_blade_index_count = 9;

template<auto& device>
void InitGrass()
{
    using namespace TCC;

    DrawIndexedIndirectArgs args[]
    {
        { .index_count = blade_chunk * blade_index_count },
        { .index_count = blade_chunk * far_blade_index_count, .start_index = blade_chunk * blade_index_count },
    };
    CreateBuffer<device, indirect_grass_buffer, BufferType::Indirect>(sizeof(args), args); 

    static constexpr u32 max_grass_count = grid_size * grid_size * (blades / blade_chunk);
    CreateBuffer<device, visible_chunks_buffer, BufferType::Structured>(max_grass_count * sizeof(float4), nullptr, sizeof(float4));
    D3D11_UNORDERED_ACCESS_VIEW_DESC uav_desc = {
        .Format = DXGI_FORMAT_UNKNOWN,
        .ViewDimension = D3D11_UAV_DIMENSION_BUFFER,
        .Buffer = { .NumElements = max_grass_count, .Flags = D3D11_BUFFER_UAV_FLAG_APPEND },
    };
    device->CreateUnorderedAccessView(visible_chunks_buffer, &uav_desc, &visible_chunks_uav);
    device->CreateShaderResourceView(visible_chunks_buffer, nullptr, &visible_chunks_srv);
    CreateBuffer<device, visible_far_chunks_buffer, BufferType::Structured>(max_grass_count * sizeof(float4), nullptr, sizeof(float4));
    device->CreateUnorderedAccessView(visible_far_chunks_buffer, &uav_desc, &visible_far_chunks_uav);
    device->CreateShaderResourceView(visible_far_chunks_buffer, nullptr, &visible_far_chunks_srv);

    // Stupid hack for no draw indirect count, since now "instances" are just chunks of patches
    // Could prolly do another compute pass for blades, but GPU no likey 11 vertex instancing
    static u16 grass_indices[blade_chunk * (blade_index_count + far_blade_index_count)];
    for (u32 i = 0; i < blade_chunk * blade_index_count; i++)
        grass_indices[i] = (i / blade_index_count) * blade_verts + blade_indices[i % blade_index_count];
    for (u32 i = 0; i < blade_chunk * far_blade_index_count; i++)
        grass_indices[blade_chunk * blade_index_count + i] = (i / far_blade_index_count) * far_blade_verts + blade_indices[i % far_blade_index_count];

    CreateBuffer<device, grass_index_buffer, BufferType::Index>(sizeof(grass_indices), grass_indices);

    CreateVertexShader<device, grass_vs, g_grass_src>();
    static constexpr D3D_SHADER_MACRO grass_far_macros[] = { { "FAR_BLADES", "1" }, { nullptr, nullptr } };
    CreateVertexShader<device, grass_far_vs, g_grass_src>(grass_far_macros);
    CreatePixelShader<device, grass_ps, g_grass_src>();
    static constexpr D3D_SHADER_MACRO grass_cs_macros[] = { { "CS", "1" }, { nullptr, nullptr } };
    CreateComputeShader<device, grass_cs, g_grass_src, grass_cs_macros>();
}

template<auto& constants>
void UpdateGrass()
{
    constants.height = 0.5f;
    constants.grid_x = (float)grid_size; 
    constants.grid_y = (float)grid_size;
    constants.spacing = 2.5f;
    constants.width = 0.05f;
    constants.thinning_distance = 100.f;
    constants.max_blades = blades;
    constants.min_blades = min_blades;
    constants.blade_chunk = blade_chunk;
    constants.far_blade_distance = 40.f;
    constants.wind_speed = 0.5f;
    constants.wind_strength = 0.33f;
}

template<auto& context>
void DrawGrass()
{
    static constexpr UINT zeros[2] = {};
    ID3D11UnorderedAccessView* chunk_uavs[] = {visible_chunks_uav, visible_far_chunks_uav};
    context->CSSetUnorderedAccessViews(0, 2, chunk_uavs, zeros);
    context->CSSetShader(grass_cs, nullptr, 0);
    context->Dispatch(grass_groups, grass_groups, 1);
    ID3D11UnorderedAccessView* null_uavs[2] = {};
    context->CSSetUnorderedAccessViews(0, 2, null_uavs, nullptr);

    context->CopyStructureCount(indirect_grass_buffer, 4, visible_chunks_uav);
    context->CopyStructureCount(indirect_grass_buffer, sizeof(DrawIndexedIndirectArgs) + 4, visible_far_chunks_uav);

    context->IASetInputLayout(nullptr);

    context->IASetIndexBuffer(grass_index_buffer, DXGI_FORMAT_R16_UINT, 0);
    context->VSSetShader(grass_vs, nullptr, 0);
    context->PSSetShader(grass_ps, nullptr, 0);
    context->VSSetShaderResources(0, 1, &visible_chunks_srv);
    context->DrawIndexedInstancedIndirect(indirect_grass_buffer, 0);

    // Cheaper version with far blades, saves a fuck ton of time
    context->VSSetShader(grass_far_vs, nullptr, 0);
    context->VSSetShaderResources(0, 1, &visible_far_chunks_srv);
    context->DrawIndexedInstancedIndirect(indirect_grass_buffer, sizeof(DrawIndexedIndirectArgs));

    // Add ground to remove the spacing in between
    context->VSSetShader(ground_vs, nullptr, 0);
    context->PSSetShader(ground_ps, nullptr, 0);
    context->Draw(6, 0);
}
