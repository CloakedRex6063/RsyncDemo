#include "common.hlsl"
#include "pbr.hlsl"

struct PixelDesc
{
    float4 position : SV_Position;
    float3 world : WORLD;
};

PixelDesc vs_main(uint v_id : SV_VertexID)
{
    uint corner = v_id < 3 ? v_id : 6 - v_id;
    float2 xz = (float2(corner & 1, corner >> 1) - 0.5) * float2(grid_x, grid_y) * spacing;
    PixelDesc output;
    output.world = float3(xz.x, 0, xz.y);
    output.position = mul(mul(float4(output.world, 1), view), proj);
    return output;
}

float4 ps_main(PixelDesc pixel) : SV_TARGET
{
    Surface surface;
    surface.normal = float3(0, 1, 0);
    surface.view_direction = surface.normal;
    surface.albedo = GRASS_ROOT_ALBEDO;
    surface.roughness = 1.0;
    surface.metallic = 0.0;
    surface.occlusion = GRASS_ROOT_OCCLUSION;
    surface.shadow = CloudShadow(pixel.world);
    return float4(SimpleTonemap(ShadeSurface(surface)), 1);
}
