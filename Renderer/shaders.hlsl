cbuffer SceneData : register(b0)
{
    float4x4 WVP;
    float4 YUVData;
};

struct PSInput
{
    float4 position : SV_POSITION;
    float4 color : COLOR;
};

PSInput VSMain(
    float3 position : POSITION,
    float4 color : COLOR)
{
    PSInput result;

    result.position =
        mul(
            float4(position, 1.0f),
            WVP
        );

    result.color = color;

    return result;
}

float4 PSMain(
    PSInput input
) : SV_TARGET
{
    float3 rgb =
        input.color.rgb;

    float3 yuv;

    yuv.x =
        0.299f * rgb.r +
        0.587f * rgb.g +
        0.114f * rgb.b;

    yuv.y =
        -0.14713f * rgb.r +
        -0.28886f * rgb.g +
        0.436f * rgb.b;

    yuv.z =
        0.615f * rgb.r +
        -0.51499f * rgb.g +
        -0.10001f * rgb.b;

    yuv.x *= YUVData.x;
    yuv.y *= YUVData.y;
    yuv.z *= YUVData.z;

    float3 outputRGB;

    outputRGB.r =
        yuv.x +
        1.13983f * yuv.z;

    outputRGB.g =
        yuv.x +
        -0.39465f * yuv.y +
        -0.58060f * yuv.z;

    outputRGB.b =
        yuv.x +
        2.03211f * yuv.y;

    if (YUVData.w > 0.5f)
    {
        outputRGB =
            1.0f -
            outputRGB;
    }

    return float4(
        saturate(outputRGB),
        input.color.a
    );
}