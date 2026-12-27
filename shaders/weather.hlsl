#include "common.hlsl"

RWTexture2D<float4> weather_tex;
[numthreads(8,8,1)]
void cs_main(uint2 id : SV_DispatchThreadID)
{
    float2 uvw = float2(id.xy) / 512.;
    
    float coverage = perlin(float3(uvw, 1), 4., 6.);
    coverage = saturate(coverage * 2. - .4);  // controls how much sky is cloudy
    
    float cloudType = saturate(perlin(float3(uvw + float2(.3, .7), 1), 2., 4.) * 2. - .3);
    
    weather_tex[id.xy] = float4(coverage, cloudType, 0., 1.);
}