#include "common.hlsl"
#include "pbr.hlsl"
// CREDITS TO ACEROLA: https://github.com/GarrettGunnell/Water/blob/main/Assets/Shaders/Water.shader
cbuffer WaterCBuf : register(b2)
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

static const float FREQ_MULT = 1.16f;
static const float AMP_MULT = .83f;
static const float NORMAL_STRENGTH = 1.f;

float3 vtx_fbm(float3 v)
{
    float f = VtxFreq;
    float a = VtxAmp;
    float speed = VtxInitialSpeed;
    float seed = VtxSeed;
    float3 p = v;
    float amp_sum = 0.f;
    float h = 0.f;
    float2 n = float2(0.f, 0.f);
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
    float2 n = float2(0.0f, 0.0f);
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
    float3 position : POS;
    float3 normal : NRM;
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
    float4 world_pos = mul(float4(input.position, 1.), PlaneModel);
    o.world_pos = world_pos.xyz;
    float3 h = float3(0.f, 0.f, 0.f), n = float3(0.f, 0.f, 0.f);
    float3 fbm = vtx_fbm(o.world_pos);
    h.y = fbm.x;
    n.xy = fbm.yz;
    float3 new_pos = input.position + h;
    float4 new_world_pos = mul(float4(new_pos, 1.), PlaneModel);
    o.world_pos = new_world_pos.xyz;
    o.position = mul(new_world_pos, mul(view, proj));;
    float3 tmp_n = normalize(float3(-n.x, 1.f, -n.y));
    o.normal = normalize(ObjectToWorldNormal(tmp_n));
    return o;
}

float4 ps_main(VSOutput i) : SV_Target
{
    Surface surface;
    surface.metallic = 0.;
    surface.albedo = float3(0.0003, 0.1356, 0.2270);
    surface.roughness = 0.1;
    surface.occlusion = 1.;
    surface.shadow = CloudShadow(i.world_pos);
    surface.view_direction = normalize(camera_position - i.world_pos);
    // SMOL_TODO: alin pls help
    // float3 light_dir = -normalize(SUN_DIRECTION);
    // float3 view_dir = 
    // float3 halfway_dir = normalize(light_dir + view_dir);
    float3 h = float3(0.f, 0.f, 0.f), n = float3(0.f, 0.f, 0.f);
    float3 fbm = px_fbm(i.world_pos);
    h = fbm.x;
    n.xy = fbm.yz;
    float3 tmp_n = normalize(float3(-n.x, 1.f, -n.y));
    n = normalize(ObjectToWorldNormal(tmp_n));
    n.xz *= NORMAL_STRENGTH;
    n = normalize(n);
    surface.normal = n;
    float ndotv = dot(n, surface.view_direction);
    surface.albedo *= pow(h, .2);
    float3 output = SimpleTonemap(ShadeSurface(surface) + FresnelSchlick(ndotv, float3(.02, .02, .02)) * sky_ambient);
    
    // SMOL_TODO: update this when we have lighting calcs
    return float4(output, 1.);
}