cbuffer SceneData : register(b0)
{
    float4x4 WVP;
    float4x4 World;
    float4x4 InvWorld;
};

struct VS_INPUT
{
    float3 Pos : POSITION;
    float2 UV : TEXCOORD;
};

struct VS_OUTPUT
{
    float4 Pos : SV_POSITION;
    float2 UV : TEXCOORD;
};

VS_OUTPUT VSMain(VS_INPUT input)
{
    VS_OUTPUT output;

    output.Pos = float4(input.Pos, 1.0f);
    output.UV = input.UV;

    return output;
}

Texture2D SceneTexture : register(t0);
SamplerState PointSampler : register(s0);

float4 PSMain(VS_OUTPUT input) : SV_Target
{
    float Gx[9] = { -1, 0, 1, -2, 0, 2, -1, 0, 1 };
    float Gy[9] = { -1, -2, -1, 0, 0, 0, 1, 2, 1 };
    uint width, height;
    SceneTexture.GetDimensions(width, height);
    float2 texel = 1.0f / float2(width, height);
    float edgeX = 0, edgeY = 0;
    float maskX = 0, maskY = 0;
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            float2 uv = saturate(input.UV + float2(j - 1, i - 1) * texel);
            float4 color = SceneTexture.Sample(PointSampler, uv);
            float intensity = dot(color.rgb, float3(0.299, 0.587, 0.114));
            int index = i * 3 + j;
            edgeX += intensity * Gx[index];
            edgeY += intensity * Gy[index];
            maskX += color.a * Gx[index];
            maskY += color.a * Gy[index];
        }
    }
    float edge = saturate(max(length(float2(edgeX, edgeY)), 0.65f * length(float2(maskX, maskY))));
    float coverage = SceneTexture.Sample(PointSampler, input.UV).a;
    float alpha = max(coverage, edge);
    return float4(edge.xxx / max(alpha, 0.0001f), alpha);
}
