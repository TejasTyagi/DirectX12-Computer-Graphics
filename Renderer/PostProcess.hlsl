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

    uint width, height;

    SceneTexture.GetDimensions(width, height);

    int2 pixel = int2(input.Pos.xy);

    int2 maximum =
        int2(width - 1, height - 1);

    float edgeX = 0.0f;
    float edgeY = 0.0f;

    float maskX = 0.0f;
    float maskY = 0.0f;

    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            int2 location =
                clamp(
                    pixel + int2(j - 1, i - 1),
                    int2(0, 0),
                    maximum
                );

            float4 color =
                SceneTexture.Load(
                    int3(location, 0)
                );

            float intensity =
                dot(
                    color.rgb,
                    float3(0.299f, 0.587f, 0.114f)
                );

            int index = i * 3 + j;

            edgeX += intensity * Gx[index];
            edgeY += intensity * Gy[index];

            maskX += color.a * Gx[index];
            maskY += color.a * Gy[index];
        }
    }

    float edge =
        length(float2(edgeX, edgeY));

    float silhouette =
        length(float2(maskX, maskY));

    float strength =
    saturate(
        max(edge * 0.85f, silhouette * 0.65f)
    );

    return float4(
        1.0f,
        1.0f,
        1.0f,
        strength
    );
}