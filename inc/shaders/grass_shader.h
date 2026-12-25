#pragma once
static const char g_grass_src[] = R"SMOL(cbuffer ConstantBuffer:register(b0){row_major float4x4 f;row_major float4x4 u;row_major float4x4 C;float x;float n;float c;float D;float a;float p;float s;float y;};float l(uint f){f=(f^61u^f>>16u)*9u;f=(f^f>>4u)*668265261u;f^=f>>15u;return float(f)/4294967296.;}float2 l(uint f,float u){u*=sqrt(l(f));float C=l(f+1u)*2.*acos(-1.);return float2(u*cos(C),u*sin(C));}
#ifdef CS
AppendStructuredBuffer<float2> r:register(u0);[numthreads(32,32,1)]void cs_main(uint3 f:SV_DispatchThreadID){if(any(f.xy>=uint2(a,p)))return;r.Append(f.xy);}
#else
StructuredBuffer<float2> r:register(t0);struct A{float4 t:SV_Position;float o:TEXCOORD0;};A vs_main(uint f:SV_InstanceID,uint c:SV_VertexID){uint b=c/11;uint2 m=r[f]*32+uint2(b%32,b/32);b=c%11;float n=(b>>1)/float(5),B=y*.5*(1.-n);float2 t=l(m.x*83492791u^m.y*50331653u,D);t=(m+t-float2(a,p)*16)*s;float v=l(m.x*73856093u^m.y*19349669u)*2.*acos(-1.);float3 z=float3(t.x,0,t.y),E=z+float3(0,x*.5,0),G=float3(cos(v),0,sin(v)),I=z+float3(0,1,0)*x+G*x*(.3+.4*l(m.x*19349663u^m.y*83492791u));E=lerp(lerp(z,E,n),lerp(E,I,n),n);z=float3(-G.z,0,G.x);E+=z*(b&1?1:-1)*B;A K;K.t=mul(mul(float4(E,1),u),C);K.o=n;return K;}float4 ps_main(A f):SV_TARGET{float3 u=float3(.05,.2,.01),I=float3(.5,.5,.1);u=lerp(u,I,pow(f.o,4.));return float4(u,1);}
#endif)SMOL";
