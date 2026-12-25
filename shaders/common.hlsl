cbuffer ConstantBuffer : register(b0)
{
    row_major float4x4 model;
    row_major float4x4 view;
    row_major float4x4 proj;

    float height;
    float wind_speed;
    float wind_strength;
    float radius;
    
    float grid_x;
    float grid_y;
    float spacing;
    float width;  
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

static const float PI = 3.14159265359;

float2 RandomPointInCircle(uint seed, float radius)
{
    float r = sqrt(Hash(seed)) * radius;
    float theta = Hash(seed + 1u) * 2.0 * PI;
    return float2(r * cos(theta), r * sin(theta));
}