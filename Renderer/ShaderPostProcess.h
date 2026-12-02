#pragma once

#include "Shader.h"

class ShaderPostProcess : public Shader
{
public:
    ShaderPostProcess();

    struct CB_PostProcess : ConstantBuffer
    {};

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
    VTX_PosTex m_layout;
};