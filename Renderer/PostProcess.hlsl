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

static const float offset = 1.0f / 2000.0f;

Texture2D SceneTexture : register(t0);

SamplerState PointSampler : register(s0);

float4 PSMain(VS_OUTPUT input) : SV_Target
{
    float Gx[9] =
    {
        -1, 0, 1,
        -2, 0, 2,
        -1, 0, 1
    };

    float Gy[9] =
    {
        -1, -2, -1,
         0, 0, 0,
         1, 2, 1
    };

    float edgeX = 0;
    float edgeY = 0;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            float2 off =
                float2(i - 1, j - 1) * offset;

            float3 sampleColor =
                SceneTexture.Sample(
                    PointSampler,
                    input.UV + off
                ).rgb;

            float intensity =
                mul(
                    sampleColor,
                    float3(0.299, 0.587, 0.114)
                );

            int index = i * 3 + j;

            edgeX += intensity * Gx[index];

            edgeY += intensity * Gy[index];
        }
    }

    float magnitude =
        sqrt(edgeX * edgeX + edgeY * edgeY);

    return float4(magnitude.xxx, 1.0f);
}