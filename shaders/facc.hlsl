#include "common.hlsl"
Texture2D<float4> ScreenTex;
RWTexture2D<float4> AccumulationBuffer;

// Credits: https://github.com/oz-qn/Godot-Frame-Accumulation-Compositor

static const float BLUR_STRENGTH = .99; // from .01 to .99

[numthreads(8,8,1)]
void cs_main(uint3 i : SV_DispatchThreadID)
{
    uint2 uv = i.xy;
    uint width, height;
    AccumulationBuffer.GetDimensions(width, height);
    if (uv.x >= width || uv.y >= height)
        return;
    float blur_delta = time * 60.;
    float delta = pow(BLUR_STRENGTH, blur_delta);
    float4 frame_color = ScreenTex.Load(int3(uv, 0));
    float4 accu_color = AccumulationBuffer[uv];
    float4 accu_blend = lerp(frame_color, accu_color, delta);
    AccumulationBuffer[uv] = accu_blend;
}