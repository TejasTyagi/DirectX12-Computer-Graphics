#pragma once

#include "Shader.h"

class ShaderSolidColor : public Shader
{
public:
    explicit ShaderSolidColor(
        XMFLOAT4 _color = XMFLOAT4(1, 1, 1, 1)
    );

    struct CB_SolidColor : ConstantBuffer
    {
        XMFLOAT4 Color;
    };

    void SetColor(XMFLOAT4 _color);

    void SetPipelineState(
        IRenderable* _renderable,
        PipelineStateDefs _def = EN_PSD_DEFAULT
    ) override;

protected:
    void CreatePipelineState() override;
    void CreateConstantBuffer(UINT64 _bufferSize) override;

private:
    VTX_Pos m_layout;
    XMFLOAT4 m_color;
};

static_assert(sizeof(ShaderSolidColor::CB_SolidColor) == 208,
    "SolidColor C++ and HLSL layouts must match.");
