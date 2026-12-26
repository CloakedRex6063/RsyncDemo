#pragma once
static const char g_test_src[] = R"SMOL(cbuffer ConstantBuffer:register(b0){float4 clear_color;};RWTexture2D<float4> Texture:register(u0);[numthreads(8,8,1)]void cs_main(uint2 dtid:SV_DispatchThreadID){Texture[dtid]=clear_color;})SMOL";
