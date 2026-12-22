struct VSInput
{
    float2 pos : POS;
    float2 uv : TEX;
};

struct VSOutput
{
    float4 pos : SV_Position;
    float2 uv : TEXCOORD;
};

Texture2D tex : register(t0);
SamplerState smp : register(s0);

VSOutput vs_main(VSInput input)
{
    VSOutput o;
    o.pos = float4(input.pos, 0., 1.);
    o.uv = input.uv;
    return o;
}

float4 ps_main(VSOutput i) : SV_Target
{
    return tex.Sample(smp, i.uv);
}