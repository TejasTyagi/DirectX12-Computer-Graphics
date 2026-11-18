#pragma once

#include "Shader.h"

constexpr auto MAX_LIGHTS = 8;

class ShaderPhong :
    public Shader
{
public:
    ShaderPhong();

    struct Material
    {
        XMFLOAT4 DiffuseColor;
        float SpecularStrength;
        int32_t TexIndDiffuse;
        int32_t TexIndSpecular;
        float pad0;
        XMFLOAT4 SpecularColor;
    };

    struct Light
    {
        XMFLOAT4 AmbientColor;

        XMFLOAT3 Position;
        float pad0;

        XMFLOAT4 Color;

        XMFLOAT3 ConstLinQuad;
        float pad1;

        XMFLOAT3 SpotDirection;
        float pad2;

        XMFLOAT2 SpotConeFalloff;
        XMFLOAT2 pad3;
    };

    struct CB_Phong :
        ConstantBuffer
    {
        Material material;

        Light lights[MAX_LIGHTS];

        UINT LightCount;
        XMFLOAT3 pad0;

        XMFLOAT4 CameraPosition;
    };

    virtual void
        SetPipelineState(IRenderable* _renderable, PipelineStateDefs _def = EN_PSD_DEFAULT)
        override;

protected:
    virtual void
        CreatePipelineState()
        override;

    virtual void
        CreateConstantBuffer(
            UINT64 _bufferSize
        )
        override;
};