#pragma once
static const char g_common_src[] = R"SMOL(cbuffer ConstantBuffer:register(b0){row_major float4x4 f;row_major float4x4 C;row_major float4x4 c;float B;float R;float Q;float P;float O;float N;float M;float L;float3 K;uint J;uint I;uint H;float G;float F;};struct E{float3 t;float3 o;float a;};static const float3 D=float3(.02,.06,.01);)SMOL";
