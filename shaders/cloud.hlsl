#include "common.hlsl"
// CREDITS TO https://github.com/SebLague/Clouds/blob/master/Assets/Scripts/Clouds/Shaders/Clouds.shader !!!!
// (and also some stuff is combined with my broken bullshit from https://github.com/lexULL/cloud9/)
// ((WHICH ATTEMPTS TO TAKE STUFF FROM SEBASTIAN HILLAIRE'S PRESENTATION WHICH I GOT FROM A SHADERTOY IMPLEMENTATION..))
cbuffer CloudCBuf : register(b1)
{
    row_major float4x4 InvProj;
    row_major float4x4 InvView;
    float3 CamPos;
    float3 LightPos;
    float3 box_min;
    float3 box_max;
};

Texture2D<float> DepthTex;
Texture3D<float4> wrl;
Texture3D<float4> ers;
Texture2D<float4> wth;
RWTexture2D<float4> SceneTex;
SamplerState smp;

// SMOL_TODO: move the important tweakable shit here to cbuf
static const float3 sigmaS = float3(.5,.5,.5); // scattering coefficient
static const float3 sigmaA = float3(.05, .05, .05); // absorption coefficient
static const float3 sigmaE = max(sigmaS + sigmaA, float3(1e-6, 1e-6, 1e-6)); // extinction coefficient
static const float SHAPE_SCALE = 1. / 200.; // base noise, bigger div give bigger clouds
static const float EROSION_SCALE = 1. / 128.; // detail noise
static const float WEATHER_SCALE = 1. / 256.; // size of cloudscapes and their gaps
static const float COVERAGE_MIN = .2; // below this weather.r = clear sky
static const float EROSION_STRENGTH = .35; // how much detail eats the edges nom nom
static const float DENSITY_MULT = .2; // cloud thickness
static const float STEP = 6.;
static const int MAX_STEPS = 64;
static const int LIGHT_STEPS = 8;
static const float OFFSET_STRENGTH = 1.; // 0 = banding 1 = noisy
static const float MAX_DIST = 900.; 
static const float FADE_START = 550.; // distance fade begins
static const float ABSORB_VIEW = 1.; // how opaque clouds look
static const float ABSORB_SUN = .3; // how dark shadowed parts get
static const float SUN_INTENSITY = 6.;
static const float3 SUN_COLOR = float3(1., .95, .85);
static const float3 AMBIENT_COLOR = float3(.45, .55, .7);
static const float PHASE_BASE = .4; // keeps clouds lit when looking away from sun
static const float PHASE_MULT = 1.; // strength of "silver lining" (as sebastian lague describes it :D) toward the sun

float2 rayBoxDist(float3 ro, float3 inv_ro)
{
    float3 t0 = (box_min - ro) * inv_ro;
    float3 t1 = (box_max - ro) * inv_ro;
    
    float3 tmin = min(t0, t1);
    float3 tmax = max(t0, t1);
    
    float dstA = max(max(tmin.x, tmin.y), tmin.z);
    float dstB = min(tmax.x, min(tmax.y, tmax.z));
    float dst_to_box = max(0, dstA);
    float dst_in_box = max(0, dstB - dst_to_box);
    return float2(dst_to_box, dst_in_box);
}

// Henyey-Greenstein
float hg(float g, float mu)
{
    float gg = g * g;
    return 1. / 12.566 * ((1. - gg) / pow(1. + gg - 2. * g * mu, 1.5));
}

float remap(float v, float lo, float hi, float newLo, float newHi)
{
    return newLo + (v - lo) / (hi - lo) * (newHi - newLo);
}

float heightFrac(float y)
{
    return saturate((y - box_min.y) / (box_max.y - box_min.y));
}

// SMOL_TODO: add an offset thingy based on time here (which u both need to include in cbuf)
float sampleDensity(float3 p)
{
    // weather: .r = coverage, .g = cloud type (0 = stratus, 1 = cumulus)
    float wind_time = time * wind_speed;

    float3 weather_offset = float3(wind_time, 0, wind_time * 0.3) * 0.05;
    float3 shape_offset = float3(wind_time, wind_time * 0.1, wind_time * 0.3) * 0.05;
    float3 erosion_offset = float3(wind_time * 0.4, -wind_time, wind_time * 0.1) * wind_strength * 0.05;
    float4 weather = wth.SampleLevel(smp, (p.xz * WEATHER_SCALE) + weather_offset.xz, 0);
    float coverage = weather.r;
    float cloudType = weather.g;
    if (coverage < COVERAGE_MIN)
        return 0.;
    float h = heightFrac(p.y);
    float stratus = saturate(remap(h, 0., .1, 0., 1.)) * saturate(remap(h, .2, .3, 1., 0.));
    float cumulus = saturate(remap(h, 0., .15, 0., 1.)) * saturate(remap(h, .7, 1., 1., 0.));
    float heightgradient = lerp(stratus, cumulus, cloudType);
    if (heightgradient <= 0.)
        return 0.;
    float4 baseshape = wrl.SampleLevel(smp, (p * SHAPE_SCALE) + shape_offset, 0);
    float lowFBM = dot(baseshape.gba, float3(.625, .25, .125));
    float minval = lerp(.65, -.1, coverage);
    float shape = saturate(remap(baseshape.r, max(lowFBM - 1., minval), 1., 0., 1.));
    shape = saturate(remap(shape, 1. - coverage, 1., 0., 1.));
    shape *= heightgradient;
    if (shape <= 0.)
        return 0.;
    float4 erosiondetail = ers.SampleLevel(smp, (p * EROSION_SCALE) + erosion_offset, 0);
    float erosion = dot(erosiondetail.rgb, float3(.625, .25, .125));
    erosion = lerp(erosion, 1. - erosion, saturate(h * 5.));
    float om = 1. - shape;
    float density = shape - (1. - erosion) * om * om * om * EROSION_STRENGTH;
    return max(0., density) * DENSITY_MULT;
}

// https://media.contentapi.ea.com/content/dam/eacom/frostbite/files/s2016-pbs-frostbite-sky-clouds-new.pdf
// https://www.guerrilla-games.com/read/the-real-time-volumetric-cloudscapes-of-horizon-zero-dawn
float3 multipleOctaves(float opticalDepth, float mu)
{
    float3 luminance = 0.;
    float a = 1., b = 1., c = 1.;
    for (int i = 0; i < 4; i++)
    {
        float phase = lerp(hg(-.1 * c, mu), hg(.3 * c, mu), .7);
        luminance += b * phase * exp(-opticalDepth * sigmaE * a * ABSORB_SUN);
        a *= .2;
        b *= .5;
        c *= .5;
    }
    return luminance;
}

// separate ray-marching loop towards the sun to accumulate lighting samples
// inspired by Sebastian Lague's implementation from "Coding Adventure: Clouds" (https://www.youtube.com/watch?v=4QOcCGI6xOU)
float3 lightmarch(float3 p, float mu, float jitter)
{
    static const int NUM_LIGHT_SAMPLES = 8;
    float3 dirToLight = normalize(LightPos);
    float stepSize = rayBoxDist(p, 1 / dirToLight).y / NUM_LIGHT_SAMPLES;
    float totalDensity = 0.;
    p += dirToLight * stepSize * (jitter - 1.);
    for (int i = 0; i < NUM_LIGHT_SAMPLES; i++)
    {
        p += dirToLight * stepSize;
        totalDensity += sampleDensity(p) * stepSize;
    }
    // beer powder stuff from https://media.contentapi.ea.com/content/dam/eacom/frostbite/files/s2016-pbs-frostbite-sky-clouds-new.pdf
    // https://www.guerrilla-games.com/read/the-real-time-volumetric-cloudscapes-of-horizon-zero-dawn
    float3 beersLaw = multipleOctaves(totalDensity, mu);
    float3 powder = 2. * (1. - exp(-totalDensity * 2. * sigmaE));
    return lerp(beersLaw * powder, beersLaw, .5 + .5 * mu); // beer-powder
}

[numthreads(8,8,1)]
void cs_main(uint3 id : SV_DispatchThreadID)
{
    if (id.x >= 1920 || id.y >= 1080)
        return;
    float2 uv = (float2(id.xy) + 0.5) / float2(1920., 1080.);
    float2 ndc = uv * 2.0 - 1.0;
    ndc.y = -ndc.y;
    float4 viewPos = mul(float4(ndc, 1.0, 1.0), InvProj);
    viewPos.xyz /= viewPos.w; 
    float3 viewRay = normalize(viewPos.xyz);
    float3 ro = CamPos;
    float3 rd = normalize(mul(float4(viewRay, 0.0), InvView).xyz);
    float nl_depth = DepthTex.SampleLevel(smp, uv, 0);
    float depth = .1 * 1000. / (1000. - nl_depth * (1000. - .1));
    float2 ray_to_container_info = rayBoxDist(ro, 1 / rd);
    float dst_to_box = ray_to_container_info.x;
    float dst_in_box = ray_to_container_info.y;
    float dstLimit = max(0., min(min(depth - ray_to_container_info.x, ray_to_container_info.y), MAX_DIST - ray_to_container_info.x));
    if (dstLimit <= 0.)
        return; // no clouds on this pixel
    
    float4 sceneColor = SceneTex[id.xy];
    static const int NUM_STEPS = 64;
    float stepSize = dstLimit / NUM_STEPS;
    // fakest blue noise ever.. altho i need to gen another noise texture AWOPFKAOPWKFAPOWFK
    float jitter = frac(52.9829189 * frac(.06711056 * float(id.x) + .00583715 * float(id.y)));
    float3 lightDir = normalize(LightPos);
    float mu = dot(rd, lightDir);
    float phase_func = PHASE_BASE + lerp(hg(-.3, mu), hg(.6, mu), .5) * PHASE_MULT;
    float3 luminance = 0.;
    float3 transmittance = 1.;
    float t = dst_to_box + stepSize * jitter;
    for (int i = 0; i < NUM_STEPS; i++)
    {
        float3 p = ro + rd * t;
        float fade = 1. - saturate((t - FADE_START) / (MAX_DIST - FADE_START));
        float density = sampleDensity(p) * fade;

        if (density > 0.0)
        {
            float3 luminancesample = SUN_COLOR * SUN_INTENSITY * phase_func * lightmarch(p, mu, jitter)
                     + AMBIENT_COLOR * lerp(.4, 1., heightFrac(p.y));
            float3 sampleT = exp(-density * stepSize * sigmaE * ABSORB_VIEW);
            luminance += transmittance * luminancesample * (1. - sampleT); // energy conservation
            transmittance *= sampleT;
            if (all(transmittance < .01))
            {
                transmittance = 0.0;
                break;
            }
        }
        t += stepSize;
    }
    float3 final = luminance + sceneColor.rgb * transmittance;
    SceneTex[id.xy] = float4(final, sceneColor.a);
}