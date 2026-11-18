#pragma once

#include "Shader.h"

class ShaderColor :
    public Shader
{
public:
    ShaderColor();

    struct CB_Color :
        ConstantBuffer
    {
        XMFLOAT4 Color;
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