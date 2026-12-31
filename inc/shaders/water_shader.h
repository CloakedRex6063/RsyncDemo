#pragma once
static const char g_water_src[] = R"SMOL(cbuffer ConstantBuffer : register(b0)
{
    row_major float4x4 model;
    row_major float4x4 view;
    row_major float4x4 proj;

    float height;
    float width;
    float spacing;
    float time;

    float grid_x;
    float grid_y;
    float thinning_distance;
    float far_blade_distance;

    float3 camera_position;
    uint blade_chunk;

    uint max_blades;
    uint min_blades;
    float wind_speed;
    float wind_strength;

    float3 sky_ambient;
    float delta_time;
    float3 sun_color;
    float sun_intensity;
    float3 cloud_ambient;
    float3 fog_color;
}

cbuffer CloudCBuf : register(b1)
{
    row_major float4x4 InvProj;
    row_major float4x4 InvView;
    float3 CamPos;
    float cloud_shadow_height;
    float3 LightPos;
    float cloud_shadow_strength;
    float3 box_min;
    float3 box_max;
    float dusk;
};

struct Box
{
    float3 center;
    float3 extents;
    float padding;
};

bool IsBoxInsidePlane(Box box, float4 plane)
{
    float reach = dot(abs(plane.xyz), box.extents) + length(plane.xz) * box.padding;
    return dot(plane.xyz, box.center) + plane.w >= -reach;
}

bool IsBoxInFrustum(Box box, float4x4 view_projection)
{
    float4 row0 = view_projection[0];
    float4 row1 = view_projection[1];
    float4 row2 = view_projection[2];
    float4 row3 = view_projection[3];

    if (!IsBoxInsidePlane(box, row3 + row0)) return false;
    if (!IsBoxInsidePlane(box, row3 - row0)) return false;
    if (!IsBoxInsidePlane(box, row3 + row1)) return false;
    if (!IsBoxInsidePlane(box, row3 - row1)) return false;
    if (!IsBoxInsidePlane(box, row2)) return false;
    return IsBoxInsidePlane(box, row3 - row2);
}

static const float WEATHER_SCALE = 1. / 256.; // size of cloudscapes and their gaps
static const float COVERAGE_MIN = .2; // below this weather.r = clear sky

float2 WeatherUV(float2 xz)
{
    return xz * WEATHER_SCALE + float2(1.0, 0.3) * time * wind_speed * 0.05;
}

float Hash(uint seed)
{
    seed = (seed ^ 61u) ^ (seed >> 16u);
    seed *= 9u;
    seed = seed ^ (seed >> 4u);
    seed *= 0x27d4eb2du;
    seed = seed ^ (seed >> 15u);
    return float(seed) / 4294967296.0;
}


float3 fade(float3 t)
{
    return t * t * t * (t * (t * 6. - 15.) + 10.);
}

// hash-based 3d value noise
float noise(float3 x)
{
    float3 p = floor(x);
    float3 f = frac(x);
    f = f * f * (float3(3.,3.,3.) - float3(2.,2.,2.) * f);
    float n = p.x + p.y * 57. + 113. * p.z;
    return lerp(
        lerp(
            lerp(Hash(n), Hash(n + 1.), f.x),
            lerp(Hash(n + 57.), Hash(n + 58.), f.x),
            f.y
        ),
        lerp(
            lerp(Hash(n + 113.), Hash(n + 114.), f.x),
            lerp(Hash(n + 170.), Hash(n + 171.), f.x),
            f.y
        ),
        f.z
    );
}


float perlinTile(float3 p, float freq)
{
    float3 Pi = fmod(floor(p), freq);
    float3 Pf = frac(p);
    float3 f = fade(Pf);

    // tileability comes from mod(Pi, freq) so corners wrap
    float n000 = noise(Pi + float3(0, 0, 0));
    float n100 = noise(fmod(Pi + float3(1, 0, 0), freq));
    float n010 = noise(fmod(Pi + float3(0, 1, 0), freq));
    float n110 = noise(fmod(Pi + float3(1, 1, 0), freq));
    float n001 = noise(fmod(Pi + float3(0, 0, 1), freq));
    float n101 = noise(fmod(Pi + float3(1, 0, 1), freq));
    float n011 = noise(fmod(Pi + float3(0, 1, 1), freq));
    float n111 = noise(fmod(Pi + float3(1, 1, 1), freq));

    return lerp(
        lerp(lerp(n000, n100, f.x), lerp(n010, n110, f.x), f.y),
        lerp(lerp(n001, n101, f.x), lerp(n011, n111, f.x), f.y),
        f.z
    );
}


float perlin(float3 p, float freq, int octaveCount)
{
    const float octaveFrequencyFactor = 2.;
    float sum = 0., weightSum = 0., weight = .5;
    for (int oct = 0; oct++ < octaveCount;)
    {
        float val = perlinTile(p * freq, freq);
        sum += val * weight;
        weightSum += weight;
        weight *= .5;
        freq *= octaveFrequencyFactor;
    }
    // float noise = (sum / weightSum) * .5 + .5;
    return saturate(sum / weightSum);
}

static const float PI = 3.14159265359;
static const float3 GRASS_ROOT_ALBEDO = float3(0.02, 0.06, 0.002);
static const float GRASS_ROOT_OCCLUSION = 0.15;

float2 RandomPointInCircle(uint seed, float radius)
{
    float r = sqrt(Hash(seed)) * radius;
    float theta = Hash(seed + 1u) * 2.0 * PI;
    return float2(r * cos(theta), r * sin(theta));
}

static const float3 GROUND_AMBIENT = float3(0.08, 0.1, 0.04);

Texture2D<float4> weather_map : register(t1);
SamplerState weather_sampler : register(s0);

float CloudShadow(float3 position)
{
    float2 xz = position.xz + LightPos.xz / LightPos.y * (cloud_shadow_height - position.y);
    float coverage = weather_map.SampleLevel(weather_sampler, WeatherUV(xz), 0).r;
    return 1.0 - cloud_shadow_strength * smoothstep(COVERAGE_MIN, 0.5, coverage);
}

struct Surface
{
    float3 normal;
    float3 view_direction;
    float3 albedo;
    float roughness;
    float metallic;
    float occlusion;
    float shadow;
};

float DistributionGGX(float n_dot_h, float alpha)
{
    float alpha2 = alpha * alpha;
    float denominator = n_dot_h * n_dot_h * (alpha2 - 1.0) + 1.0;
    return alpha2 / (PI * denominator * denominator);
}

float VisibilitySmith(float n_dot_l, float n_dot_v, float alpha)
{
    float k = alpha * 0.5;
    return 0.25 / ((n_dot_l * (1.0 - k) + k) * (n_dot_v * (1.0 - k) + k));
}

float3 FresnelSchlick(float cos_theta, float3 f0)
{
    return f0 + (1.0 - f0) * pow(1.0 - cos_theta, 5.0);
}

float3 DirectLighting(Surface surface)
{
    float3 half_direction = normalize(LightPos + surface.view_direction);
    float n_dot_l = saturate(dot(surface.normal, LightPos));
    float n_dot_v = saturate(dot(surface.normal, surface.view_direction));
    float n_dot_h = saturate(dot(surface.normal, half_direction));
    float l_dot_h = saturate(dot(LightPos, half_direction));
    float alpha = surface.roughness * surface.roughness;

    float3 fresnel = FresnelSchlick(l_dot_h, lerp(0.04, surface.albedo, surface.metallic));
    float3 specular = fresnel * DistributionGGX(n_dot_h, alpha) * VisibilitySmith(n_dot_l, n_dot_v, alpha);
    float3 diffuse = (1.0 - fresnel) * (1.0 - surface.metallic) * surface.albedo / PI;
    return (diffuse + specular) * sun_color * sun_intensity * n_dot_l * surface.shadow;
}

// Until we have ibl
float3 AmbientLighting(Surface surface)
{
    return surface.albedo * lerp(GROUND_AMBIENT, sky_ambient, surface.normal.y * 0.5 + 0.5);
}

float3 ShadeSurface(Surface surface)
{
    return (DirectLighting(surface) + AmbientLighting(surface)) * surface.occlusion;
}

// Until remi adds the good shit in
float3 SimpleTonemap(float3 color)
{
    return pow(saturate(1.0 - exp(-color)), 1.0 / 2.2);
}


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
})SMOL";
