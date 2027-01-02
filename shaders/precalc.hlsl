#include "common.hlsl"
RWTexture2D<float4> backbuffer;

[numthreads(8,8,1)]
void cs_main(uint3 id : SV_DispatchThreadID)
{
    uint2 res;
    backbuffer.GetDimensions(res.x, res.y);
    if (id.x >= res.x || id.y >= res.y)
        return;
    float2 uv = float2(id.xy) + 0.5;
    
    float t = 0.;
    float2 pos = float2(0., res.y * .5);
    float w = precalc_progress * res.x;
    float h = 200.f;
    if ((uv.x > pos.x - w * .5) && (uv.x < pos.x + w * .5) &&
        (uv.y > pos.y - h * .5) && (uv.y < pos.y + h * .5))
    {
        t = 1.;
    }
    
    float4 rect_color = float4(1., 1., 1., t);
    
    backbuffer[id.xy] = lerp(float4(0., 0., 0., 1.), rect_color, rect_color.a);
}