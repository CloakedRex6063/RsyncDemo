#pragma once
static const char g_test_src[] = R"SMOL(cbuffer ConstantBuffer:register(b0){float4 C;};RWTexture2D<float4> f:register(u0);[numthreads(8,8,1)]void main(uint2 m:SV_DispatchThreadID){f[m]=C;})SMOL";
