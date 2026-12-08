#pragma once

#include "Shader.h"

constexpr auto MAX_LIGHTS = 8;

class ShaderPhong : public Shader
{
public:
    ShaderPhong();

    struct Material
    {
        XMFLOAT4 DiffuseColor;
        float SpecularStrength;
        int32_t TexIndDiffuse;
        int32_t TexIndSpecular;
        int32_t TexIndNormal;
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

    struct CB_Phong : ConstantBuffer
    {
        Material material;

        Light lights[MAX_LIGHTS];

        UINT LightCount;
        UINT InstancingEnabled;
        XMFLOAT2 pad0;

        XMFLOAT4 CameraPosition;
    };

    virtual void SetPipelineState(
        IRenderable* _renderable,
        PipelineStateDefs _def = EN_PSD_DEFAULT
    ) override;

protected:
    virtual void CreatePipelineState() override;

    virtual void CreateConstantBuffer(
        UINT64 _bufferSize
    ) override;

private:
    VTX_PosNormTexTanBit m_layout;
};
static_assert(sizeof(ShaderPhong::CB_Phong) == 1040, "Constant buffer layout mismatch.");
