static const float3 normals[6]    = { float3(0, 0, 1), float3(0, 0, -1), float3(1, 0, 0), float3(-1, 0, 0), float3(0, 1, 0), float3(0, -1, 0) };
static const float3 tangents[6]   = { float3(1, 0, 0), float3(-1, 0, 0), float3(0, 0, -1), float3(0, 0, 1), float3(1, 0, 0), float3(1, 0, 0) };
static const float3 bitangents[6] = { float3(0, 1, 0), float3(0, 1, 0), float3(0, 1, 0), float3(0, 1, 0), float3(0, 0, -1), float3(0, 0, 1) };
static const uint corners[6] = { 0, 1, 2, 0, 2, 3 };

struct PixelDesc
{
    float4 position : SV_POSITION;
    float2 texcoord : TEX;
    float4 color    : COL;
};

cbuffer ConstantBuffer : register(b0)
{
    row_major float4x4 model;
    row_major float4x4 view;
    row_major float4x4 proj;
}

PixelDesc vs_main(uint id : SV_VertexID)
{
    PixelDesc output;

    uint face = id / 6;
    uint corner = corners[id % 6];
    float2 c = float2(corner < 2 ? -1 : 1, corner == 1 || corner == 2 ? 1 : -1);

    float3 normal = normals[face];
    float3 position = (normal + c.x * tangents[face] + c.y * bitangents[face]) * 0.5;

    output.position = mul(mul(mul(float4(position, 1), model), view), proj);
    output.texcoord = c * float2(0.5, -0.5) + 0.5;
    output.color = float4(normal * 0.5 + 0.5, 1);

    return output;
}

float4 ps_main(PixelDesc pixel) : SV_TARGET
{
    return pixel.color;
}