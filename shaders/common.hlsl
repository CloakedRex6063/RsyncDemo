cbuffer ConstantBuffer : register(b0)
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
    float precalc_progress;

    float3 fog_color;
    float _p3;

    float exposure;
    float contrast;
    float saturation;
    float _p4;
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

float3 GammaDecode(float3 c)
{
    return pow(c, 2.2);
}

float3 GammaEncode(float3 c)
{
    return pow(c, 1.0/2.2);
}

float LinearToSrgb(float c)
{
    c = saturate(c);
    return c <= 0.0031308
        ? 12.92 * c
        : 1.055 * pow(c, 1.0 / 2.4) - 0.055;
}

float SrgbToLinear(float c)
{
    c = saturate(c);
    return c <= 0.04045
        ? c / 12.92
        : pow((c + 0.055) / 1.055, 2.4);
}

float3 LinearToSrgb(float3 c)
{
    c = saturate(c);
    float3 low = 12.92 * c;
    float3 high = 1.055 * pow(c, 1.0 / 2.4) - 0.055;
    return c <= 0.0031308
        ? low
        : high;
}

float3 SrgbToLinear(float3 c)
{
    c = saturate(c);
    float3 low = c / 12.92;
    float3 high = pow((c + 0.055) / 1.055, 2.4);
    return c <= 0.04045
        ? low
        : high;
}