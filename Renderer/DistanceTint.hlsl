#define MAX_TEXTURES 8
#define MAX_LIGHTS 9

cbuffer SceneData : register(b0)
{
    float4x4 WVP;
    float4x4 World;
    float4x4 InvWorld;
    float4 PlayerAndRange;
    int TextureIndex;
    uint IsBackground;
    uint SpotlightsEnabled;
    uint LightCount;
    float4 Lights[MAX_LIGHTS];
};

Texture2D g_Textures[MAX_TEXTURES] : register(t0);
SamplerState g_Sampler : register(s0);

struct VSInput
{
    float3 position : POSITION;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD0;
};

struct PSInput
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD0;
    float3 pixelWorld : TEXCOORD1;
};

PSInput VSMain(VSInput input)
{
    PSInput output;
    output.position = mul(float4(input.position, 1.0f), WVP);
    output.pixelWorld = mul(float4(input.position, 1.0f), World).xyz;
    output.uv = input.uv;
    return output;
}

float4 SampleTexture(int index, float2 uv)
{
    if (index == 0) return g_Textures[0].Sample(g_Sampler, uv);
    if (index == 1) return g_Textures[1].Sample(g_Sampler, uv);
    if (index == 2) return g_Textures[2].Sample(g_Sampler, uv);
    if (index == 3) return g_Textures[3].Sample(g_Sampler, uv);
    if (index == 4) return g_Textures[4].Sample(g_Sampler, uv);
    if (index == 5) return g_Textures[5].Sample(g_Sampler, uv);
    if (index == 6) return g_Textures[6].Sample(g_Sampler, uv);
    if (index == 7) return g_Textures[7].Sample(g_Sampler, uv);
    return float4(1, 1, 1, 1);
}

float3 DistanceTint(float2 pixelPosition)
{
    float d = distance(pixelPosition, PlayerAndRange.xy);
    float red = saturate((PlayerAndRange.z - d) / PlayerAndRange.z);
    float green = saturate((d - PlayerAndRange.z) / PlayerAndRange.w);
    return float3(red, green, 0.0f);
}

float SpotlightStrength(float2 pixelPosition, float4 light)
{
    const float height = 5.0f;
    float3 ray = float3(pixelPosition - light.xy, height);
    float cosTheta = ray.z / length(ray);
    float outerRadius = light.z;
    float innerRadius = outerRadius * 0.40f;
    float outerCos = height / sqrt(height * height + outerRadius * outerRadius);
    float innerCos = height / sqrt(height * height + innerRadius * innerRadius);
    return light.w * smoothstep(outerCos, innerCos, cosTheta);
}

float4 PSMain(PSInput input) : SV_TARGET
{
    float2 uv = input.uv;

    if (IsBackground != 0)
        uv = lerp(float2(0.18f, 0.10f), float2(0.82f, 0.90f), uv);

    float4 texel = SampleTexture(TextureIndex, uv);
    float3 color = texel.rgb;

    if (IsBackground != 0 && SpotlightsEnabled != 0)
    {
        float illumination = 0.48f;
        for (uint i = 0; i < min(LightCount, (uint)MAX_LIGHTS); ++i)
            illumination += SpotlightStrength(input.pixelWorld.xy, Lights[i]);
        color *= 0.48f;

        color += float3(1.0f, 1.0f, 1.0f) *
            max(0.0f, illumination - 0.48f) *
            0.55f;
    }

    color = saturate(color + DistanceTint(input.pixelWorld.xy));
    return float4(color, texel.a);
}
