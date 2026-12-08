cbuffer SceneData : register(b0)
{
    float4x4 WVP;
    float4x4 World;
    float4x4 InvWorld;
    int TextureIndex;
    float3 Padding;
};
Texture2D WindowTexture : register(t0);
SamplerState PointSampler : register(s0);
struct VSInput { float3 pos : POSITION; float2 uv : TEXCOORD0; };
struct PSInput { float4 pos : SV_POSITION; float2 uv : TEXCOORD0; };
PSInput VSMain(VSInput input)
{
    PSInput output;
    output.pos = mul(float4(input.pos, 1), WVP);
    output.uv = input.uv;
    return output;
}
float4 PSMain(PSInput input) : SV_TARGET
{
    float4 color = WindowTexture.Sample(PointSampler, input.uv);
    clip(color.a - 0.001f);
    return color;
}
