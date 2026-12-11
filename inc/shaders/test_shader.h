#pragma once
static const char g_test_src[] = R"SMOL(cbuffer ConstantBuffer:register(b0){float4 C;};RWTexture2D<float4> c:register(u0);[numthreads(8,8,1)]void cs_main(uint2 n:SV_DispatchThreadID){c[n]=C;})SMOL";
