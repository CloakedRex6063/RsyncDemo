#pragma once
static const char g_common_src[] = R"SMOL(cbuffer ConstantBuffer:register(b0){row_major float4x4 f;row_major float4x4 C;row_major float4x4 B;float S;float R;float Q;float P;float O;float N;float M;float L;float3 K;uint J;uint I;uint H;float G;float F;};struct E{float3 t;float3 o;float f;};)SMOL";
