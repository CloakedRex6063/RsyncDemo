#include "common.hlsl"

float4 vs_main(uint v_id : SV_VertexID) : SV_Position
{
    uint corner = v_id < 3 ? v_id : 6 - v_id;
    float2 xz = (float2(corner & 1, corner >> 1) - 0.5) * float2(grid_x, grid_y) * spacing;
    return mul(mul(float4(xz.x, 0, xz.y, 1), view), proj);
}

float4 ps_main() : SV_TARGET
{
    return float4(0.05, 0.2, 0.01, 1);
}
