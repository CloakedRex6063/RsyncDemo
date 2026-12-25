#include "common.hlsl"

#ifdef CS
AppendStructuredBuffer<float2> visible_patches : register(u0);
[numthreads(32,32,1)]
void cs_main(uint3 id : SV_DispatchThreadID)
{
    bool visible = true;
    if(any(id.xy >= uint2(grid_x, grid_y))) return;

    //TODO: Add frustum culling

    visible_patches.Append(id.xy);
}
#else
StructuredBuffer<float2> visible_patches : register(t0);

struct PixelDesc
{
    float4 position : SV_Position;
    float uv : TEXCOORD0;
};

static const uint MAX_VERTS = 11;

PixelDesc vs_main(uint i_id : SV_InstanceID, uint v_id : SV_VertexID)
{
    uint2 tile = visible_patches[i_id];
    uint blade = v_id / MAX_VERTS;
    uint2 cell = tile * 32 + uint2(blade % 32, blade / 32);
    uint vert = v_id % MAX_VERTS;

    float t = (vert >> 1) / float(MAX_VERTS / 2);
    float side = (vert & 1) ? 1 : - 1;

    float half_width = width * 0.5 * (1.0 - t);

    // Yes these are random fucking numbers i came up with
    uint seed_rotation = cell.x * 73856093u ^ cell.y * 19349669u;
    uint seed_height   = cell.x * 19349663u ^ cell.y * 83492791u;
    uint seed_position = cell.x * 83492791u ^ cell.y * 50331653u;
    float2 offset = RandomPointInCircle(seed_position, radius);

    float2 xz = (cell + offset - float2(grid_x, grid_y) * 16) * spacing;
    float rotation = Hash(seed_rotation) * 2.0 * PI;
    float3 p0 = float3(xz.x, 0, xz.y);

    float rand_height = Hash(seed_height);
    float3 p1 = p0 + float3(0, height * 0.5, 0);
    
    float base_lean = 0.3 + 0.4 * rand_height;
    float3 blade_direction = float3(cos(rotation), 0, sin(rotation));
    float3 p2 = p0 + float3(0,1,0) * height + blade_direction * height * base_lean;
 
    // Bezier curve
    float3 pos = lerp(lerp(p0, p1, t), lerp(p1, p2, t), t);
    float3 side_direction = float3(-blade_direction.z, 0, blade_direction.x);
    pos += side_direction * side * half_width;

    PixelDesc output;
    output.position = mul(mul(float4(pos, 1), view), proj);
    output.uv = t;
    return output;
}

float4 ps_main(PixelDesc pixel) : SV_TARGET
{
    float3 base_color = float3(0.05, 0.2, 0.01);
    float3 tip_color = float3(0.5, 0.5, 0.1);
    float3 grass_color = lerp(base_color, tip_color, pow(pixel.uv, 4.0));
    return float4(grass_color, 1);
}

#endif
