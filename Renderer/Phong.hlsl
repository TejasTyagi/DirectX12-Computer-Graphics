#define MAX_LIGHTS 8
#define MAX_TEXTURES 8

struct Material
{
    float4 DiffuseColor;
    float SpecularStrength;
    int texIndDiffuse;
    int texIndSpecular;
    int texIndNormal;
    float4 SpecularColor;
};

struct Light
{
    float4 AmbientColor;

    float3 Position;
    float pad0;

    float4 Color;

    float3 ConstLinQuad;
    float pad1;

    float3 SpotDirection;
    float pad2;

    float2 SpotConeFalloff;
    float2 pad3;
};

cbuffer SceneData : register(b0)
{
    float4x4 WVP;
    float4x4 World;
    float4x4 InvWorld;

    Material material;
    Light lights[MAX_LIGHTS];

    uint lightCount;
    uint instancingEnabled;
    float2 pad0;

    float4 CameraPosition;
};

struct PSInput
{
    float4 position : SV_POSITION;
    float3 normal : NORMAL0;
    float2 uv : TEXCOORD0;
    float3 pixelWorld : POSITION0;
    float3 viewDirection : POSITION1;
    float3x3 TBN : TANGENTSPACE;
};

struct VSInput
{
    float3 position : POSITION;
    float3 normal : NORMAL0;
    float2 uv : TEXCOORD0;
    float3 tangent : TANGENT0;
    float3 bitangent : BITANGENT0;

    float4 instWorld0 : INSTANCE_WORLD0;
    float4 instWorld1 : INSTANCE_WORLD1;
    float4 instWorld2 : INSTANCE_WORLD2;
    float4 instWorld3 : INSTANCE_WORLD3;
    float4 instInv0 : INSTANCE_INV0;
    float4 instInv1 : INSTANCE_INV1;
    float4 instInv2 : INSTANCE_INV2;
    float4 instInv3 : INSTANCE_INV3;
};

Texture2D g_Textures[MAX_TEXTURES] : register(t0);

SamplerState g_sampler : register(s0);

float4 SampleTexture(
    int index,
    float2 uv
)
{
    if (index == -1)
        return float4(0, 0, 0, 1);

    if (index == 0)
        return g_Textures[0].Sample(g_sampler, uv);

    if (index == 1)
        return g_Textures[1].Sample(g_sampler, uv);

    if (index == 2)
        return g_Textures[2].Sample(g_sampler, uv);

    if (index == 3)
        return g_Textures[3].Sample(g_sampler, uv);

    if (index == 4)
        return g_Textures[4].Sample(g_sampler, uv);

    if (index == 5)
        return g_Textures[5].Sample(g_sampler, uv);

    if (index == 6)
        return g_Textures[6].Sample(g_sampler, uv);

    if (index == 7)
        return g_Textures[7].Sample(g_sampler, uv);

    return float4(1, 0, 1, 1);
}

PSInput VSMain(
    VSInput _input
)
{
    PSInput result;

    float4x4 world = World;
    float4x4 invWorld = InvWorld;

    float4 worldPos =
        float4(_input.position, 1.0f);

    if (instancingEnabled == 1)
    {
        float4x4 instanceWorld = float4x4(_input.instWorld0, _input.instWorld1,
            _input.instWorld2, _input.instWorld3);
        float4x4 instanceNormal = float4x4(_input.instInv0, _input.instInv1,
            _input.instInv2, _input.instInv3);
        world = mul(instanceWorld, World);
        invWorld = mul(instanceNormal, InvWorld);
        worldPos = mul(worldPos, instanceWorld);
    }

    result.position =
        mul(worldPos, WVP);

    result.normal =
        mul(
            float4(_input.normal, 0.0f),
            invWorld
        ).xyz;

    result.uv =
        _input.uv;

    result.pixelWorld =
        mul(
            float4(_input.position, 1.0f),
            world
        ).xyz;

    result.viewDirection =
        normalize(
            CameraPosition.xyz -
            result.pixelWorld
        );

    float3 T =
        normalize(
            mul(
                float4(_input.tangent, 0.0f),
                world
            ).xyz
        );

    float3 B =
        normalize(
            mul(
                float4(_input.bitangent, 0.0f),
                world
            ).xyz
        );

    float3 N =
        normalize(
            mul(
                float4(_input.normal, 0.0f),
                world
            ).xyz
        );

    result.TBN =
        float3x3(T, B, N);

    return result;
}

float4 PSMain(
    PSInput input
) : SV_TARGET
{
    float4 diffColor =
        material.texIndDiffuse == -1
        ? float4(1, 1, 1, 1)
        : SampleTexture(
            material.texIndDiffuse,
            input.uv
        );

    if (diffColor.a == 0.0f)
    {
        discard;
    }

    input.normal =
        normalize(input.normal);

    if (material.texIndNormal != -1)
    {
        input.normal =
            SampleTexture(
                material.texIndNormal,
                input.uv
            ).xyz;

        input.normal =
            input.normal * 2.0f - 1.0f;

        input.normal =
            normalize(
                mul(
                    input.normal,
                    input.TBN
                )
            );
    }

    float3 finalColor =
        float3(0.0f, 0.0f, 0.0f);

    for (
        uint count = 0;
        count < lightCount;
        count++
    )
    {
        float3 lightDir =
            normalize(
                lights[count].Position -
                input.pixelWorld
            );

        float lambertianStrength =
            clamp(
                dot(lightDir, input.normal),
                0.0f,
                1.0f
            );

        float3 refl =
            reflect(
                -lightDir,
                input.normal
            );

        float specularStrength =
            pow(
                max(
                    dot(
                        refl,
                        normalize(CameraPosition.xyz - input.pixelWorld)
                    ),
                    0.0f
                ),
                material.SpecularStrength
            );

        float distance =
            length(
                lights[count].Position -
                input.pixelWorld
            );

        float att =
            1.0f /
            (
                lights[count].ConstLinQuad[0] +
                lights[count].ConstLinQuad[1] *
                distance +
                lights[count].ConstLinQuad[2] *
                distance * distance
            );

        float4 ambientColor =
            diffColor *
            lights[count].AmbientColor;

        float4 diffuseColor =
            lambertianStrength *
            diffColor *
            material.DiffuseColor *
            att;

        float4 specularColor =
            specularStrength *
            SampleTexture(
                material.texIndSpecular,
                input.uv
            ) *
            material.SpecularColor *
            att;

        finalColor +=
            (
                (
                    ambientColor +
                    diffuseColor +
                    specularColor
                ) *
                lights[count].Color
            ).rgb;
    }

    return float4(
        finalColor,
        diffColor.a
    );
}