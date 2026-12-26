#pragma once
static const char g_cloud_src[] = R"SMOL(cbuffer CloudCBuf:register(b0){row_major float4x4 f;row_major float4x4 C;float3 c;float3 B;float3 D;float3 R;};Texture2D<float> S;Texture3D<float4> T,U;Texture2D<float4> Q;RWTexture2D<float4> P;SamplerState O;static const float3 b=f3(.5),M=f3(.05),L=max(b+M,f3(1e-6)),K=float3(90.,150.,240.);[numthreads(8,8,1)])SMOL";
