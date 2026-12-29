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
