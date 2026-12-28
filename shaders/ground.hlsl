#include "common.hlsl"
#include "pbr.hlsl"

float4 vs_main(uint v_id : SV_VertexID) : SV_Position
{
    uint corner = v_id < 3 ? v_id : 6 - v_id;
    float2 xz = (float2(corner & 1, corner >> 1) - 0.5) * float2(grid_x, grid_y) * spacing;
    return mul(mul(float4(xz.x, 0, xz.y, 1), view), proj);
}

float4 ps_main() : SV_TARGET
{
    Surface surface;
    surface.normal = float3(0, 1, 0);
    surface.view_direction = surface.normal;
    surface.albedo = GRASS_ROOT_ALBEDO;
    surface.roughness = 1.0;
    surface.metallic = 0.0;
    surface.occlusion = GRASS_ROOT_OCCLUSION;
    return float4(SimpleTonemap(ShadeSurface(surface)), 1);
}
