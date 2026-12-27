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

static const float3 sigmaS = float3(.5,.5,.5); // scattering coefficient
static const float3 sigmaA = float3(.05, .05, .05); // absorption coefficient
static const float3 sigmaE = max(sigmaS + sigmaA, float3(1e-6, 1e-6, 1e-6)); // extinction coefficient
static const float3 tileSize = float3(90., 150., 240.); // bigger = fewer, larger clouds

// Camera space matches OpenGL convention where cam forward is -z. In unity forward is positive z.
// (https://docs.unity3d.com/ScriptReference/Camera-cameraToWorldMatrix.html)
//float3 viewVector = mul(unity_CameraInvProjection, float4(v.uv * 2 - 1, 0, -1));
//output.viewVector = mul(unity_CameraToWorld, float4(viewVector,0));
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

// implements the Schneider-Vos Perlin-Worley remap technique from Horizon Zero Dawn's cloud system
// https://media.contentapi.ea.com/content/dam/eacom/frostbite/files/s2016-pbs-frostbite-sky-clouds-new.pdf
// https://www.guerrilla-games.com/read/the-real-time-volumetric-cloudscapes-of-horizon-zero-dawn
float sampleDensity(float3 p)
{
    // sample weather texture - .r = coverage, .g = cloud type (0=stratus, 1=cumulus)
    float2 weatherUV = p.xz / 600.; // 600. = hard-coded value that I played with for too long to try to get better looking results
    float4 weatherSample = wth.SampleLevel(smp, weatherUV, 0);
    float coverage = weatherSample.r;
    float cloudType = weatherSample.g;
    // smaller clouds that end up looking as single random points on the screen get ignored
    static const float COVERAGE_BOUNDS = .15;
    if (coverage < COVERAGE_BOUNDS)
        return 0.;

    // tile the 3D texture with cross-fade blending to hide seams
    float3 pLocal = fmod(p, tileSize);
    pLocal += tileSize * step(pLocal, float3(-1e-6, -1e-6, -1e-6));
    float3 tileBlend = smoothstep(0., .5, pLocal / tileSize) * smoothstep(1., .5, pLocal / tileSize);
    float3 pLocal2 = fmod(p + tileSize * .5, tileSize);
    pLocal2 += tileSize * step(pLocal2, float3(-1e-6, -1e-6, -1e-6));

    // sample both tile positions with all 4 channels
    float4 wrlSample1 = wrl.SampleLevel(smp, pLocal / tileSize * .3 + .5, 0);
    float4 wrlSample2 = wrl.SampleLevel(smp, pLocal2 / tileSize * .3 + .5, 0);

    // remap perlin-worley (R) using low-freq worley FBM (GBA) as minimum
    float lowFreqFBM1 = wrlSample1.y * .625 + wrlSample1.z * .25 + wrlSample1.w * .125;
    float lowFreqFBM2 = wrlSample2.y * .625 + wrlSample2.z * .25 + wrlSample2.w * .125;
    float minVal = lerp(.65, -.1, coverage); // high coverage = low minimum = more cloud passes through
    float cloudMap1 = saturate(remap(wrlSample1.x, max(-(1. - lowFreqFBM1), minVal), 1., 0., 1.));
    float cloudMap2 = saturate(remap(wrlSample2.x, max(-(1. - lowFreqFBM2), minVal), 1., 0., 1.));

    // cross-fade between two offset samples to hide tile seams
    float cloudMap = lerp(cloudMap2, cloudMap1, tileBlend.x * tileBlend.z);

    // coverage remap: low coverage = only densest parts survive
    // coverage*coverage makes falloff nonlinear (sharper edges at low coverage)
    cloudMap = saturate(remap(cloudMap, 1. - coverage, 1., 0., 1.));

    // vertical height gradient blended by cloud type
    float cloudMap2h = saturate((p.y - box_min.y) / (box_max.y - box_min.y));

    // stratus: thin flat layer in lower 20-30% of the layer
    float stratusGradient = saturate(remap(cloudMap2h, 0., .1, 0., 1.))
                          * saturate(remap(cloudMap2h, .2, .3, 1., 0.));

    // cumulus: tall puffy clouds, density peaks in middle, tapers at top
    float cumulusGradient = saturate(remap(cloudMap2h, 0., .15, 0., 1.))
                          * saturate(remap(cloudMap2h, .7, 1., 1., 0.));

    
    cloudMap *= lerp(stratusGradient, cumulusGradient, cloudType);
    if (cloudMap <= 0.)
        return 0.;

    // erosion texture (Seb section 4.3): separate 32^3 high-freq Worley
    // sampled at 3x base frequency to add wispy fine detail
    float3 erosionUV = pLocal / tileSize * 3. + float3(.5, .5, .5);
    float4 erosionNoise = ers.SampleLevel(smp, erosionUV, 0);
    float erosionFBM = erosionNoise.r * .625 + erosionNoise.g * .25 + erosionNoise.b * .125;

    // flip erosion at cloud base to create wispy undersides (Frostbite technique)
    // bottom: inverted = stringy wisps, top: normal = rounded tops
    erosionFBM = lerp(erosionFBM, 1. - erosionFBM, saturate(cloudMap2h * 5.));

    // apply erosion: erodes cloud edges, .2 controls strength
    static const float EROSION_STRENGTH = .2;
    float cloudMapOut = saturate(remap(cloudMap, erosionFBM * EROSION_STRENGTH, 1., 0., 1.));

    return .99 * cloudMapOut;
}

float3 multipleOctaves(float extinction, float mu, float stepL)
{
    float3 luminance = float3(0.,0.,0.);
    float a = 1., b = 1., c = 1., phase;
    for (float i = 0.; i < 4.; i++)
    {
        phase = lerp(hg(-.1 * c, mu), hg(.3 * c, mu), .7);
        luminance += b * phase * exp(-stepL * extinction * sigmaE * a);
        a *= .2;
        b *= .5;
        c *= .5;
    }
    return luminance;
}

// separate ray-marching loop towards the sun to accumulate lighting samples
// inspired by Sebastian Lague's implementation from "Coding Adventure: Clouds" (https://www.youtube.com/watch?v=4QOcCGI6xOU)
float lightmarch(float3 p, float mu)
{
    static const int NUM_LIGHT_SAMPLES = 8;
    float3 dirToLight = normalize(LightPos);
    float2 lightDist = rayBoxDist(p, 1 / dirToLight);
    float stepSize = lightDist.y / float(NUM_LIGHT_SAMPLES);
    float totalDensity = 0.;
    for (int i = 0; i < NUM_LIGHT_SAMPLES; i++)
    {
        p += dirToLight * stepSize;
        totalDensity += max(0., sampleDensity(p) * stepSize);
    }
    float3 beersLaw = multipleOctaves(totalDensity, mu, stepSize);
    float3 powder = 2. * (1. - exp(-totalDensity * 2. * sigmaE));
    return lerp(beersLaw * powder, beersLaw, .5 + .5 * mu); // beer-powder
}

[numthreads(8,8,1)]
void cs_main(uint3 id : SV_DispatchThreadID)
{
    float2 uv = float2(id.xy) / float2(1920., 1080.) -.5;
    uv /= float2(.5625, 1.); // .5625 = 1080./1920.
    uv.y = -uv.y; // I don't know why the y axis was flipped :?
    float3 viewVector = mul(InvProj, float4(uv * 2 - 1, 0, -1));
    viewVector = mul(InvView, float4(viewVector, 0));
    float3 ro = CamPos;
    float vl = length(viewVector);
    float3 rd = viewVector / float3(vl, vl, vl);
    float nl_depth = DepthTex.SampleLevel(smp, uv, 0);
    float depth = .1 * 1000. / (1000. - nl_depth * (1000. - .1));
    float2 ray_to_container_info = rayBoxDist(ro, float3(1, 1, 1) / rd);
    float dst_to_box = ray_to_container_info.x;
    float dst_in_box = ray_to_container_info.y;
    float3 entry = ro + rd * dst_to_box;
    float dst_travelled = 0; // this should be equal to that blue noise approx from cloud9
    float dstLimit = min(depth - dst_to_box, dst_in_box);
    
    float4 sceneColor = SceneTex[id.xy];
    static const int NUM_STEPS = 64;
    float stepSize = dstLimit / NUM_STEPS;
    float jitter = frac(52.9829189 * frac(.06711056 * float(id.x) + .00583715 * float(id.y))); // blue-noise approximation
    float3 stepVec = rd * stepSize;
    float3 rayPos = entry + stepVec * jitter;
    float3 lightDir = normalize(LightPos);
    float mu = dot(rd, lightDir);
    float phase_func = lerp(hg(-.3, mu), hg(.3, mu), .7);
    float3 luminance = 0.;
    float3 transmittance = 1.;
    float3 sunLight = float3(1., 1., 1.) * 64.; // 64. is light strength
    for (int i = 0; i < NUM_STEPS; i++)
    {
        rayPos += stepVec;
        float3 tosample = rayPos - ro;
        float distFade = 1. - saturate((length(tosample) - 400.) / 300.);
        float density = sampleDensity(rayPos) * stepSize * distFade;
        float cloudHeight = saturate((rayPos.y - box_min.y) / (box_max.y - box_min.y));
        float3 ambient = float3(1., 1., 1.) * lerp(0.02, 0.6, cloudHeight);

        if (density > 0.0)
        {
            float3 sampleSigmaE = sigmaE * density;
            float3 luminanceSample = 0.1 * ambient + sunLight * phase_func * lightmarch(rayPos, mu);
            luminanceSample *= sigmaS * density;
            float3 sampleTransmittance = exp(-sampleSigmaE);
            luminance += transmittance * (luminanceSample - luminanceSample * sampleTransmittance) / max(sampleSigmaE, 1e-6);

            transmittance *= sampleTransmittance;
            if (max(transmittance.x, max(transmittance.y, transmittance.z)) <= 0.001)
            {
                transmittance = 0.0;
                break;
            }
        }
    }
    float3 final = luminance + sceneColor.rgb * transmittance;
    SceneTex[id.xy] = float4(final, sceneColor.a);
}