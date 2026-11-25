cbuffer SceneData : register(b0)
{
    float4x4 WVP;
    float4x4 World;
    float4x4 InvWorld;
    float4 Color;
};

float4 VSMain(float3 position : POSITION) : SV_POSITION
{
    return mul(float4(position, 1.0f), WVP);
}

float4 PSMain(float4 position : SV_POSITION) : SV_TARGET
{
    return Color;
}
