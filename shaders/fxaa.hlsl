// Source: https://blog.simonrodriguez.fr/articles/2016/07/implementing_fxaa.html

Texture2D<float4> source_texture : register(t0);
RWTexture2D<float4> output_texture : register(u0);
SamplerState linear_clamp : register(s0); 

static const float EDGE_THRESHOLD_MIN = 0.004;
static const float EDGE_THRESHOLD_MAX = 0.02;
static const float SUBPIXEL_QUALITY = 0.75;
static const int ITERATIONS = 12;
static const float QUALITY[ITERATIONS] = { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.5, 2.0, 2.0, 2.0, 2.0, 4.0 };

float Luma(float3 rgb)
{
    return sqrt(dot(rgb, float3(0.299, 0.587, 0.114)));
}

float SampleLuma(float2 uv)
{
    return Luma(source_texture.SampleLevel(linear_clamp, uv, 0).rgb);
}

[numthreads(8, 8, 1)]
void cs_main(uint3 id : SV_DispatchThreadID)
{
    uint width, height;
    source_texture.GetDimensions(width, height);
    float2 inverse_screen_size = 1 / float2(width, height);
    const float2 uv = (float2(id.xy) + 0.5) * inverse_screen_size;
    const float3 color_center = source_texture.SampleLevel(linear_clamp, uv, 0).rgb;

    const float luma_center = Luma(color_center);
    const float luma_up    = Luma(source_texture.SampleLevel(linear_clamp, uv, 0, int2(0, -1)).rgb);
    const float luma_down  = Luma(source_texture.SampleLevel(linear_clamp, uv, 0, int2(0, 1)).rgb);
    const float luma_left  = Luma(source_texture.SampleLevel(linear_clamp, uv, 0, int2(-1, 0)).rgb);
    const float luma_right = Luma(source_texture.SampleLevel(linear_clamp, uv, 0, int2(1, 0)).rgb);

    const float luma_min = min(luma_center, min(min(luma_up, luma_down), min(luma_left, luma_right)));
    const float luma_max = max(luma_center, max(max(luma_up, luma_down), max(luma_left, luma_right)));
    const float luma_range = luma_max - luma_min;

    if (luma_range < max(EDGE_THRESHOLD_MIN, luma_max * EDGE_THRESHOLD_MAX))
    {
        output_texture[id.xy] = float4(color_center, 1.0);
        return;
    }

    const float luma_up_left    = Luma(source_texture.SampleLevel(linear_clamp, uv, 0, int2(-1, -1)).rgb);
    const float luma_up_right   = Luma(source_texture.SampleLevel(linear_clamp, uv, 0, int2(1, -1)).rgb);
    const float luma_down_left  = Luma(source_texture.SampleLevel(linear_clamp, uv, 0, int2(-1, 1)).rgb);
    const float luma_down_right = Luma(source_texture.SampleLevel(linear_clamp, uv, 0, int2(1, 1)).rgb);

    const float luma_up_down       = luma_up + luma_down;
    const float luma_left_right    = luma_left + luma_right;
    const float luma_left_corners  = luma_up_left + luma_down_left;
    const float luma_right_corners = luma_up_right + luma_down_right;
    const float luma_up_corners    = luma_up_left + luma_up_right;
    const float luma_down_corners  = luma_down_left + luma_down_right;

    const float edge_horizontal = abs(-2.0 * luma_left + luma_left_corners)
                                + abs(-2.0 * luma_center + luma_up_down) * 2.0
                                + abs(-2.0 * luma_right + luma_right_corners);
    const float edge_vertical = abs(-2.0 * luma_up + luma_up_corners)
                              + abs(-2.0 * luma_center + luma_left_right) * 2.0
                              + abs(-2.0 * luma_down + luma_down_corners);
    const bool is_horizontal = edge_horizontal >= edge_vertical;

    const float luma1 = is_horizontal ? luma_up : luma_left;
    const float luma2 = is_horizontal ? luma_down : luma_right;
    const float gradient1 = abs(luma1 - luma_center);
    const float gradient2 = abs(luma2 - luma_center);
    const bool is1_steepest = gradient1 >= gradient2;
    const float gradient_scaled = 0.25 * max(gradient1, gradient2);
    const float luma_local_average = 0.5 * ((is1_steepest ? luma1 : luma2) + luma_center);

    float step_length = is_horizontal ? inverse_screen_size.y : inverse_screen_size.x;
    step_length = is1_steepest ? -step_length : step_length;
    const float2 step_across = is_horizontal ? float2(0.0, step_length) : float2(step_length, 0.0);

    const float2 step_along = is_horizontal ? float2(inverse_screen_size.x, 0.0) : float2(0.0, inverse_screen_size.y);
    const float2 edge_uv = uv + step_across * 0.5;
    float2 uv1 = edge_uv - step_along;
    float2 uv2 = edge_uv + step_along;
    float luma_end1 = SampleLuma(uv1) - luma_local_average;
    float luma_end2 = SampleLuma(uv2) - luma_local_average;
    bool reached1 = abs(luma_end1) >= gradient_scaled;
    bool reached2 = abs(luma_end2) >= gradient_scaled;

    [loop]
    for (int i = 1; i < ITERATIONS && !(reached1 && reached2); i++)
    {
        if (!reached1)
        {
            uv1 -= step_along * QUALITY[i];
            luma_end1 = SampleLuma(uv1) - luma_local_average;
            reached1 = abs(luma_end1) >= gradient_scaled;
        }
        if (!reached2)
        {
            uv2 += step_along * QUALITY[i];
            luma_end2 = SampleLuma(uv2) - luma_local_average;
            reached2 = abs(luma_end2) >= gradient_scaled;
        }
    }

    const float distance1 = is_horizontal ? uv.x - uv1.x : uv.y - uv1.y;
    const float distance2 = is_horizontal ? uv2.x - uv.x : uv2.y - uv.y;
    const float pixel_offset = 0.5 - min(distance1, distance2) / (distance1 + distance2);

    const bool is_center_smaller = luma_center < luma_local_average;
    const float luma_nearest_end = distance1 < distance2 ? luma_end1 : luma_end2;
    const bool correct_variation = (luma_nearest_end < 0.0) != is_center_smaller;
    const float edge_offset = correct_variation ? pixel_offset : 0.0;

    const float luma_average = (2.0 * (luma_up_down + luma_left_right) + luma_left_corners + luma_right_corners) / 12.0;
    const float sub_pixel = smoothstep(0.0, 1.0, abs(luma_average - luma_center) / luma_range);
    const float sub_pixel_offset = sub_pixel * sub_pixel * SUBPIXEL_QUALITY;

    const float2 final_uv = uv + step_across * max(edge_offset, sub_pixel_offset);
    output_texture[id.xy] = float4(source_texture.SampleLevel(linear_clamp, final_uv, 0).rgb, 1.0);
}