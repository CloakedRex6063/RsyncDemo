#include "common.hlsl"
cbuffer WaterCBuf : register(b1)
{
    row_major float4x4 PlaneModel;
    row_major float4x4 InvTransposedPlaneModel;
    // vertex shader part
    float VtxFreq;
    float VtxAmp;
    float VtxInitialSpeed;
    float VtxSeed;
    float VtxMaxPeak;
    float VtxPeakOffset;
    float VtxDrag;
    float VtxHeight;
    float VtxSpeedRamp;
    float VtxSeedIter;
    // pixel shader part
    float PxFreq;
    float PxAmp;
    float PxInitialSpeed;
    float PxSeed;
    float PxMaxPeak;
    float PxPeakOffset;
    float PxDrag;
    float PxHeight;
    float PxSpeedRamp;
    float PxSeedIter;
    int   WaveCount;
};

static const float FREQ_MULT = .5f;
static const float AMP_MULT = .2f;

float3 vtx_fbm(float3 v)
{
    float f = VtxFreq;
    float a = VtxAmp;
    float speed = VtxInitialSpeed;
    float seed = VtxSeed;
    float3 p = v;
    float amp_sum = 0.f;
    float h = 0.f;
    float2 n = 0.f;
    for (int wave_idx = 0; wave_idx < WaveCount; wave_idx++)
    {
        float2 d = normalize(float2(cos(seed), sin(seed)));
        float x = dot(d, p.xz) * f + time * speed;
        float wave = a * exp(VtxMaxPeak * sin(x) - VtxPeakOffset);
        float dx = VtxMaxPeak * wave * cos(x);
        h += wave;
        p.xz += d * -dx * a * VtxDrag;
        amp_sum += a;
        f *= FREQ_MULT;
        a *= AMP_MULT;
        speed *= VtxSpeedRamp;
        seed += VtxSeedIter;
    }
    float3 o = float3(h, n.x, n.y) / amp_sum;
    o.x *= VtxHeight;
    return o;
}

float3 px_fbm(float3 v)
{
    float f = PxFreq;
    float a = PxAmp;
    float speed = PxInitialSpeed;
    float seed = PxSeed;
    float3 p = v;
    float h = 0.0f;
    float2 n = 0.0f;	
    float amp_sum = 0.0f;
    for (int wi = 0; wi < WaveCount; ++wi)
    {
        float2 d = normalize(float2(cos(seed), sin(seed)));
        float x = dot(d, p.xz) * f + time * speed;
        float wave = a * exp(PxMaxPeak * sin(x) - PxPeakOffset);
        float2 dw = f * d * (PxMaxPeak * wave * cos(x));
        h += wave;
        p.xz += -dw * a * PxDrag;	
        n += dw;	
        amp_sum += a;
        f *= FREQ_MULT;
        a *= AMP_MULT;
        speed *= PxSpeedRamp;
        seed += PxSeedIter;
    }
    float3 output = float3(h, n.x, n.y) / amp_sum;
    output.x *= PxHeight;
    return output;
}

struct VSInput
{
    float4 position : POSITION;
    float3 normal : NORMAL;
};

struct VSOutput
{
    float4 position : SV_Position;
    float3 normal : TEXCOORD1;
    float3 world_pos : TEXCOORD2;
};

float3 ObjectToWorldNormal(float3 normal)
{
    return normalize(mul((float3x3) InvTransposedPlaneModel, normal));
}

VSOutput vs_main(VSInput input)
{
    VSOutput o;
    o.world_pos = mul(input.position, PlaneModel);
    float3 h = 0.f, n = 0.f;
    float3 fbm = vtx_fbm(o.world_pos);
    h.y = fbm.x;
    n.xy = fbm.yz;
    float4 new_pos = input.position + float4(h, 0.f);
    o.world_pos = mul(new_pos, PlaneModel);
    o.position = mul(o.world_pos, mul(view, proj));;
    float3 tmp_n = normalize(float3(-n.x, 1.f, -n.y));
    o.normal = normalize(ObjectToWorldNormal(tmp_n));
    return o;
}

float4 ps_main(VSOutput i) : SV_Target
{
    // SMOL_TODO: update this when we have lighting calcs
    return float4(0.f, 0.f, 1.f, 1.f);
}