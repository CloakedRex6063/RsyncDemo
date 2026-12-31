#include "common.hlsl"

Texture2D<float4> RenderTex : register(t0);
RWTexture2D<float4> Swapchain : register(u0);

// CREDITS to https://www.shadertoy.com/view/cd3XWr for the AgX implementation
// and Blender's implementation for some matrices
#define AGX_LOOK 0

static const float3x3 agx_inset = float3x3(
    0.856627153315983, 0.0951212405381588, 0.0482516061458583,
    0.137318972929847, 0.7612419906025910, 0.1014390364675620,
    0.111898212999950, 0.0767994186031903, 0.8113023683968590);

static const float3x3 agx_outset = float3x3(
    1.1271005818144368, -0.1106066430966032, -0.0164939387178346,
   -0.1413297634984383,  1.1578237022162720, -0.0164939387178343,
   -0.1413297634984383, -0.1106066430966029,  1.2519364065950405);

static const float min_ev = -12.47393f;
static const float max_ev = 4.026069f;

float3 agxDefaultContrastApprox(float3 x)
{
    float3 x2 = x * x;
    float3 x4 = x2 * x2;

    return +15.5 * x4 * x2
            - 40.14 * x4 * x
            + 31.96 * x4
            - 6.868 * x2 * x
            + 0.4298 * x2
            + 0.1191 * x
            - 0.00232;
}

float3 agx(float3 val)
{
    val = max(val, 0.0f);
    val = mul(agx_inset, val);
    val = max(val, 1e-10f);

    val = clamp(log2(val), min_ev, max_ev);
    val = (val - min_ev) / (max_ev - min_ev);

    val = agxDefaultContrastApprox(val);
    return val;
}

float3 agxLook(float3 val)
{
    float3 offset = float3(0.0, 0.0, 0.0);
    float3 slope = float3(1.0, 1.0, 1.0);
    float3 power = float3(1.0, 1.0, 1.0);
    float sat = 1.15;

#if AGX_LOOK == 1
    // Golden
    slope = float3(1.0, 0.95, 0.9);
    power = float3(0.8, 0.8, 0.8);
    sat = 0.8;
#elif AGX_LOOK == 2
    // Punchy
    slope = float3(1.0, 1.0, 1.0);
    power = float3(1.35, 1.35, 1.35);
    sat = 1.4;
#endif

    val = pow(max(val * slope + offset, 0.0f), power);

    static const float3 lw = float3(0.2589235355689848,
                                    0.6104985346066525,
                                    0.1305779298243628);
    float luma = dot(val, lw);
    return luma + sat * (val - luma);
}

float3 agxEotf(float3 val)
{
    val = mul(agx_outset, val);
    val = saturate(val);

    val = pow(val, float3(2.2, 2.2, 2.2));

    return max(val, 0.0f);
}

float3 TonemapAgX(float3 luminance)
{
    luminance = agx(luminance);
    luminance = agxLook(luminance);
    luminance = agxEotf(luminance);
    return luminance;
}

// What used to be "SimpleTonemap"
float3 TonemapExponential(float3 c)
{
	return 1.0 - exp(-c);
}


float3 Saturation(float3 color, float strength)
{
    float luma = dot(color, float3(0.2126, 0.7152, 0.0722));
    return lerp(luma.xxx, color, strength);
}

float3 Contrast(float3 color, float strength)
{
    return (color - 0.5) * strength + 0.5;
}


[numthreads(8,8,1)]
void cs_main(uint3 id : SV_DispatchThreadID)
{
    if (id.x >= 1920 || id.y >= 1080)
        return;

    float4 raw = RenderTex[id.xy].rgba;
    float3 result = raw.rgb * exposure;
    result = TonemapAgX(result);
    result = GammaEncode(result);

    result = Contrast(result, contrast);
    result = Saturation(result, saturation);

    Swapchain[id.xy] = float4(result, raw.a);
}