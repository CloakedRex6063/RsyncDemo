RWTexture3D<float4> wrl;
RWTexture3D<float4> ers;

float Hash(uint seed)
{
    seed = (seed ^ 61u) ^ (seed >> 16u);
    seed *= 9u;
    seed = seed ^ (seed >> 4u);
    seed *= 0x27d4eb2du;
    seed = seed ^ (seed >> 15u);
    return float(seed) / 4294967296.0;
}

float3 hash3(float3 c)
{
    uint3 u = uint3(c);
    uint s = (u.x * 73856093u) ^ (u.y * 19349663u) ^ (u.z * 83492791u);
    return float3(Hash(s), Hash(s + 1u), Hash(s + 2u));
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

float worley(float3 p, float cellCount)
{
    float3 pCell = p * cellCount;
    float3 base = floor(pCell);
    float d = 1e10;
    for (int z = -1; z <= 1; z++)
        for (int y = -1; y <= 1; y++)
            for (int x = -1; x <= 1; x++)
            {
                float3 c = base + float3(x, y, z);
                float3 wrapped = c - cellCount * floor(c / cellCount); // positive modulo, keeps it tileable
                float3 v = pCell - (c + hash3(wrapped));
                d = min(d, dot(v, v));
            }
    return saturate(sqrt(d)); // actual distance; squared gives sharper, smaller blobs
}

float remap(float v, float oMin, float oMax, float nMin, float nMax)
{
    return nMin + ((v - oMin) / (oMax - oMin) * (nMax - nMin));
}

[numthreads(8,8,8)]
void cs_main(uint3 i : SV_DispatchThreadID)
{
    float3 uvw = float3(i) / 128.;
    float p = perlin(uvw, 8., 4.);
    // high-freq worley FBM for blending with perlin
    float pw0 = 1. - worley(uvw, 4. * 2.);
    float pw1 = 1. - worley(uvw, 4. * 8.);
    float pw2 = 1. - worley(uvw, 4. * 14.);
    float pwFBM = pw0 * .625 + pw1 * .25 + pw2 * .125;

    float perlinWorley = remap(p, 0., 1., pwFBM, 1.);

    // low-freq worley FBMs (GBA channels)
    float w0 = 1. - worley(uvw, 4.);
    float w1 = 1. - worley(uvw, 8.);
    float w2 = 1. - worley(uvw, 16.);
    float w3 = 1. - worley(uvw, 32.);
    float w4 = 1. - worley(uvw, 64.);

    float wFBM0 = w1 * .625 + w2 * .25 + w3 * .125;
    float wFBM1 = w2 * .625 + w3 * .25 + w4 * .125;
    float wFBM2 = w3 * .75 + w4 * .25; // 2 octaves only

    wrl[i] = float4(
        saturate(perlinWorley),
        saturate(wFBM0),
        saturate(wFBM1),
        saturate(wFBM2)
    );
    
    if (all(i < 32u))
    {
        float3 e = float3(i) / 32.;
        float e0 = 1. - worley(e, 4.), e1 = 1. - worley(e, 8.),
          e2 = 1. - worley(e, 16.), e3 = 1. - worley(e, 32.);
        ers[i] = float4(saturate(e0 * .625 + e1 * .25 + e2 * .125),
                    saturate(e1 * .625 + e2 * .25 + e3 * .125),
                    saturate(e2 * .75 + e3 * .25), 1.);
    }
}