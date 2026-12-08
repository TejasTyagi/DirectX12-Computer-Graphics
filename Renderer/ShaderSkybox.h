#pragma once

#include "Shader.h"

class ShaderSkybox :
    public Shader
{
public:
    ShaderSkybox();

    struct alignas(256) CB_Skybox :
        ConstantBuffer
    {
        XMFLOAT4X4 View;
        XMFLOAT4X4 Projection;
    };

    virtual void SetPipelineState(
        IRenderable* _renderable,
        PipelineStateDefs _def =
        EN_PSD_DEFAULT
    ) override;

protected:
    virtual void CreatePipelineState() override;

    virtual void CreateConstantBuffer(
        UINT64 _bufferSize
    ) override;

private:
    VTX_Pos m_layout;
};