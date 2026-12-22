#pragma once
static const char g_cube_src[] = R"SMOL(struct C{float3 t:POS;float3 o:NRM;};struct I{float4 t:SV_POSITION;float4 r:COL;};cbuffer ConstantBuffer:register(b0){row_major float4x4 f;row_major float4x4 L;row_major float4x4 M;};I vs_main(C m){I r;r.t=mul(mul(mul(float4(m.t,1),f),L),M);r.r=float4(m.o*.5+.5,1);return r;}float4 ps_main(I f):SV_TARGET{return f.r;})SMOL";
