#include "common.hlsl"
#include "pbr.hlsl"

float2 PatchCenter(uint2 tile)
{
    return (tile + 0.5 - float2(grid_x, grid_y) * 0.5) * spacing;
}

float2 RandomPointInSquare(uint seed, float size)
{
    return (float2(Hash(seed), Hash(seed + 1u)) - 0.5) * size;
}

float EaseIn(float t, float power)
{
    return pow(t, power);
}

float EaseOut(float x, float power)
{
    return 1.0 - pow(1.0 - x, power);
}

float Remap(float value, float from_min, float from_max, float to_min, float to_max)
{
    return to_min + (value - from_min) * (to_max - to_min) / (from_max - from_min);
}

float Noise2D(float2 p)
{
    int2 i = int2(floor(p));
    float2 f = frac(p);
    f = f * f * (3.0 - 2.0 * f);

    float a = Hash(uint(i.x + i.y * 57));
    float b = Hash(uint(i.x + 1 + i.y * 57));
    float c = Hash(uint(i.x + (i.y + 1) * 57));
    float d = Hash(uint(i.x + 1 + (i.y + 1) * 57));
    return lerp(lerp(a, b, f.x), lerp(c, d, f.x), f.y);
}

float3 ApplyWind(float3 position)
{
    float wind_angle = Remap(Noise2D(position.xz * 0.05 + 0.05 * time), 0.0, 1.0, 0.0, 2.0 * PI);
    float wind_noise = Noise2D(position.xz * 0.25 + time * wind_speed);
    float wind_lean = EaseIn(sin(EaseIn(wind_noise, 2.0)), 2.0) * 1.25 * wind_strength;
    return float3(cos(wind_angle), 0, sin(wind_angle)) * wind_lean;
}

void MakePersistentLength(float3 v0, inout float3 v1, inout float3 v2, float blade_length)
{
    float3 v01 = v1 - v0;
    float3 v12 = v2 - v1;
    float l1 = length(v01) + length(v12);
    float l0 = length(v2 - v0);
    float scale = blade_length / ((2.0 * l0 + l1) / 3.0);
    v1 = v0 + v01 * scale;
    v2 = v1 + v12 * scale;
}

static const float MAX_LOD_WIDEN = 7.0;

struct PatchChunk
{
    float2 tile;
    float first_blade;
    float blade_count;
};

#ifdef CS
AppendStructuredBuffer<PatchChunk> visible_chunks : register(u0);
AppendStructuredBuffer<PatchChunk> visible_far_chunks : register(u1);
[numthreads(32,32,1)]
void cs_main(uint3 id : SV_DispatchThreadID)
{
    bool visible = true;
    if(any(id.xy >= uint2(grid_x, grid_y))) return;

    uint2 tile = id.xy;
    float2 xz = PatchCenter(tile);
    Box box;
    box.center = float3(xz.x, height * 0.5, xz.y);
    float max_width = width * MAX_LOD_WIDEN;
    box.extents = float3(spacing * 0.5, height * 0.5 + max_width, spacing * 0.5);
    box.padding = height + max_width * 1.5;
    if(IsBoxInFrustum(box, transpose(mul(view, proj))))
    {
        float camera_distance = distance(camera_position, box.center);
        float lod = smoothstep(0.0, thinning_distance, camera_distance);

        PatchChunk chunk;
        chunk.tile = tile;
        chunk.blade_count = lerp(float(max_blades), float(min_blades), lod);
        [loop] for(uint first = 0; float(first) < chunk.blade_count; first += blade_chunk)
        {
            chunk.first_blade = first;
            if(camera_distance < far_blade_distance) visible_chunks.Append(chunk);
            else visible_far_chunks.Append(chunk);
        }
    }
}
#else
StructuredBuffer<PatchChunk> visible_chunks : register(t0);

struct PixelDesc
{
    float4 position : SV_Position;
    float uv : TEXCOORD0;
    float3 normal : NORMAL;
    float3 bulge : BULGE;
    float3 to_camera : CAMERA;
    nointerpolation float variation : VARIATION;
    nointerpolation float shadow : SHADOW;
};

#ifdef FAR_BLADES
#define MAX_VERTS 5u
#else
#define MAX_VERTS 11u
#endif

PixelDesc vs_main(uint i_id : SV_InstanceID, uint v_id : SV_VertexID)
{
    PatchChunk chunk = visible_chunks[i_id];
    uint2 tile = chunk.tile;
    uint blade = chunk.first_blade + v_id / MAX_VERTS;
    uint vert = v_id % MAX_VERTS;

    float t = (vert >> 1) / float(MAX_VERTS / 2);
    float side = (vert & 1) ? 1 : - 1;

    float lod_fade = saturate(chunk.blade_count - blade);
    float widen = min(max_blades / chunk.blade_count, MAX_LOD_WIDEN);
    float blade_width = width * (1.0 - t) * widen * lod_fade;

    // Yes these are random fucking numbers i came up with
    uint seed_position = tile.x * 73856093u ^ tile.y * 19349669u ^ blade * 83492791u;
    uint seed_rotation = seed_position ^ 0x9E3779B9u;
    uint seed_height   = seed_position ^ 0x85EBCA6Bu;
    uint seed_variation = seed_position ^ 0xC2B2AE35u;

    float2 xz = PatchCenter(tile) + RandomPointInSquare(seed_position, spacing);
    float rotation = Hash(seed_rotation) * 2.0 * PI;
    float3 p0 = float3(xz.x, 0, xz.y);

    float rand_height = Hash(seed_height);
    float3 p1 = p0 + float3(0, height * 0.5, 0);
    
    float base_lean = 0.3 + 0.4 * rand_height;
    float3 blade_direction = float3(cos(rotation), 0, sin(rotation));
    float3 p2 = p0 + float3(0,1,0) * height + blade_direction * height * base_lean + ApplyWind(p0);
    MakePersistentLength(p0, p1, p2, height);
 
    // Bezier curve
    float3 pos = lerp(p0, lerp(lerp(p0, p1, t), lerp(p1, p2, t), t), lod_fade);
    float3 side_direction = float3(-blade_direction.z, 0, blade_direction.x);
    float3 tangent = normalize(lerp(p1 - p0, p2 - p1, t));
    float3 normal = cross(side_direction, tangent);

    float3 view_direction = normalize(camera_position - pos);
    float view_dot_normal = saturate(dot(normal.xz, view_direction.xz));
    float thicken = EaseOut(1.0 - view_dot_normal, 4.0);
    float3 adjustment = normalize(cross(view_direction, normal)) * thicken * blade_width;
    pos += side_direction * side * blade_width * 0.5 + adjustment;

    PixelDesc output;
    output.position = mul(mul(float4(pos, 1), view), proj);
    output.uv = t;
    output.normal = normalize(normal);
    // Gives a nice round look to the blade
    output.bulge = side_direction * side * 0.5 * (1.0 - t);
    output.to_camera = camera_position - pos;
    output.variation = Hash(seed_variation);
    output.shadow = CloudShadow(p0);
    return output;
}

float4 ps_main(PixelDesc pixel) : SV_TARGET
{
    Surface surface;
    surface.view_direction = normalize(pixel.to_camera);
    float facing = dot(pixel.normal, surface.view_direction) < 0.0 ? -1.0 : 1.0;
    surface.normal = normalize(pixel.normal * facing + pixel.bulge);
    float3 tip_albedo = lerp(float3(0.36, 0.66, 0.01), float3(0.2, 0.5, 0.005), pixel.variation);
    surface.albedo = lerp(GRASS_ROOT_ALBEDO, tip_albedo, pixel.uv * pixel.uv);
    surface.roughness = lerp(0.45, 0.8, saturate(length(pixel.to_camera) / 60.0)) + (pixel.variation - 0.5) * 0.2;
    surface.metallic = 0.0;
    surface.occlusion = lerp(GRASS_ROOT_OCCLUSION, 1.0, pixel.uv);
    surface.shadow = pixel.shadow;

    return float4(SimpleTonemap(ShadeSurface(surface)), 1);
}

#endif
