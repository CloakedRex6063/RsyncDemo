struct VertexDesc
{
    float3 position : POS;
    float3 normal : NRM;
};

struct PixelDesc
{
    float4 position : SV_POSITION;
    float4 color    : COL;
};

cbuffer ConstantBuffer : register(b0)
{
    row_major float4x4 model;
    row_major float4x4 view;
    row_major float4x4 proj;
}

PixelDesc vs_main(VertexDesc input)
{
    PixelDesc output;    
    output.position = mul(mul(mul(float4(input.position, 1), model), view), proj);
    output.color = float4(input.normal * 0.5 + 0.5, 1);

    return output;
}

float4 ps_main(PixelDesc pixel) : SV_TARGET
{
    return pixel.color;
}