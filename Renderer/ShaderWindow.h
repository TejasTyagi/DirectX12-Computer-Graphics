#pragma once
#include "Shader.h"

class ShaderWindow : public Shader
{
public:
    ShaderWindow();
    struct CB_Window : ConstantBuffer
    {
        int TextureIndex;
        float Padding[3];
    };
    void SetPipelineState(IRenderable* _renderable, PipelineStateDefs _def = EN_PSD_DEFAULT) override;
protected:
    void CreatePipelineState() override;
    void CreateConstantBuffer(UINT64 _bufferSize) override;
private:
    VTX_PosTex m_layout;
};
