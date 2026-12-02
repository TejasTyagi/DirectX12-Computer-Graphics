#include "ShaderPostProcess.h"
#include "Renderer.h"

ShaderPostProcess::ShaderPostProcess()
{
    SetShaderFile(L"PostProcess.hlsl");
}

void ShaderPostProcess::CreatePipelineState()
{
    SetVertexType(&m_layout);

    SetInputElementDescs(
        m_layout.InputElementDescs
    );

    SetInputElemDescSize(
        _countof(m_layout.InputElementDescs)
    );

    SetConstantBufferSize(
        sizeof(CB_PostProcess)
    );

    Shader::CreatePipelineState();
}

void ShaderPostProcess::CreateConstantBuffer(
    UINT64 _bufferSize
)
{
    Shader::CreateConstantBuffer(
        sizeof(CB_PostProcess)
    );
}

void ShaderPostProcess::SetPipelineState(
    IRenderable* _renderable,
    PipelineStateDefs _def
)
{
    Shader::SetPipelineState(
        _renderable,
        EN_PSD_POST_PROCESS
    );
}