struct VSOut
{
    float4 pos : SV_POSITION;
    float2 uv : TEXCOORD0;
};

VSOut VSMain(uint vertex_id : SV_VERTEXID)
{
    VSOut o;
    o.pos = float4(vertex_id >> 1, vertex_id & 1, 0, 0.5) * 4 - 1;
    o.uv = float2(vertex_id >> 1, 0.5 - (vertex_id & 1)) * 2;
    return o;
}

Texture2D<float> DepthTex : register(t0);
SamplerState smp : register(s0);

cbuffer CamCBuf : register(b0)
{
    row_major float4x4 InvProj;
    float3 Pos;
    float3 Fwd;
    float3 box_min;
    float3 box_max;
    float3 pad;
};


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

float3 reconstructViewRay(float2 uv)
{
    float2 ndc = uv * 2. - 1.;
    ndc.y = -ndc.y;
    float4 clip = float4(ndc, 1., 1.);
    float4 view = mul(InvProj, clip);
    return normalize(view.xyz / view.w);
}

// SMOL_TODO: CONTINUE FROM https://github.com/SebLague/Clouds/blob/master/Assets/Scripts/Clouds/Shaders/CloudSky.shader
float4 PSMain(VSOut o) : SV_TARGET
{
    float nl_depth = DepthTex.Sample(smp, o.uv);
    float4 clip_pos = float4(o.uv.x * 2. - 1., 1. - o.uv.y * 2., nl_depth, 1.);
    float4 view_pos = mul(InvProj, clip_pos);
    view_pos /= view_pos.w;
    float depth = view_pos.z;
    float3 view_vec = normalize(Fwd);
    float max_dst = depth / abs(view_vec.z); // dist along ray to geometry
    float tenter, texit;

    tenter = max(tenter, 0.);
    texit = min(texit, length(view_pos.xyz)); // or use max_dst
    if (texit <= tenter)
        discard;
    // reconstruct camera ray
    // intersect cloud bounding box
    // raymarch clouds

    return float4(cloudColor, cloudAlpha);
}