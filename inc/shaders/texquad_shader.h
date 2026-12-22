#pragma once
static const char g_texquad_src[] = R"SMOL(struct C{float2 t:POS;float2 r:TEX;};struct D{float4 t:SV_Position;float2 r:TEXCOORD;};Texture2D p:register(t0);SamplerState s:register(s0);D vs_main(C p){D S;S.t=float4(p.t,0.,1.);S.r=p.r;return S;}float4 ps_main(D S):SV_Target{return p.Sample(s,S.r);})SMOL";
