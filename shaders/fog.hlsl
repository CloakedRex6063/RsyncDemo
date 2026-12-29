#include "common.hlsl"
#include "pbr.hlsl"

Texture2D<float> depth_texture : register(t0);
RWTexture2D<float4> scene_texture : register(u0);

static const float FOG_DENSITY = 0.006;
static const float FOG_BASE_HEIGHT = 5.0;
static const float FOG_HEIGHT_FALLOFF = 0.08;
static const float FOG_MAX_DISTANCE = 1000.0;
static const float3 FOG_ABSORPTION = float3(0.05, 0.05, 0.05);
static const float FOG_SUN_INTENSITY = 4.0;
static const float FOG_SCATTERING_FACTOR = 0.3;
static const int FOG_STEPS = 32;

float3 WorldPosFromDepth(float depth, float2 uv)
{
    float4 view_space = mul(float4((uv * 2.0 - 1.0) * float2(1, -1), depth, 1.0), InvProj);
    return mul(float4(view_space.xyz / view_space.w, 1.0), InvView).xyz;
}

float GetFogDensity(float height)
{
    return exp(-max(0.0, height - FOG_BASE_HEIGHT) * FOG_HEIGHT_FALLOFF) * FOG_DENSITY;
}

float PhaseHG(float cos_theta, float g)
{
    float g2 = g * g;
    return (1.0 - g2) / pow(1.0 + g2 - 2.0 * g * cos_theta, 1.5) / (4.0 * PI);
}

[numthreads(8, 8, 1)]
void cs_main(uint3 id : SV_DispatchThreadID)
{
    float2 uv = (float2(id.xy) + 0.5) / float2(1920.0, 1080.0);
    float3 to_pixel = WorldPosFromDepth(depth_texture[id.xy], uv) - CamPos;
    float3 ray_dir = normalize(to_pixel);
    float step_size = min(length(to_pixel), FOG_MAX_DISTANCE) / FOG_STEPS;

    float3 sun = sun_color * FOG_SUN_INTENSITY * PhaseHG(dot(ray_dir, LightPos), FOG_SCATTERING_FACTOR);
    float jitter = frac(52.9829189 * frac(dot(float2(id.xy), float2(0.06711056, 0.00583715))));
    float3 extinction = 1.0 + FOG_ABSORPTION;
    float3 transmittance = 1.0;
    float3 scattering = 0.0;
    for (int i = 0; i < FOG_STEPS; i++)
    {
        float3 position = CamPos + ray_dir * step_size * (i + jitter);
        float density = GetFogDensity(position.y);
        float3 light = fog_color + sun * CloudShadow(position);
        float3 step_transmittance = exp(-density * extinction * step_size);
        scattering += transmittance * light / extinction * (1.0 - step_transmittance);
        transmittance *= step_transmittance;
    }

    float4 scene_color = scene_texture[id.xy];
    scene_texture[id.xy] = float4(scene_color.rgb * transmittance + scattering, scene_color.a);
}