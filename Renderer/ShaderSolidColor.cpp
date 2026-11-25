#include "ShaderSolidColor.h"

ShaderSolidColor::ShaderSolidColor(XMFLOAT4 _color)
    : m_color(_color)
{
    SetShaderFile(L"SolidColor.hlsl");
}

void ShaderSolidColor::SetColor(XMFLOAT4 _color)
{
    m_color = _color;
}

void ShaderSolidColor::CreatePipelineState()
{
    SetVertexType(&m_layout);
    SetInputElementDescs(m_layout.InputElementDescs);
    SetInputElemDescSize(_countof(m_layout.InputElementDescs));
    SetConstantBufferSize(sizeof(CB_SolidColor));
    Shader::CreatePipelineState();
}

void ShaderSolidColor::CreateConstantBuffer(UINT64 _bufferSize)
{
    Shader::CreateConstantBuffer(sizeof(CB_SolidColor));
}

void ShaderSolidColor::SetPipelineState(
    IRenderable* _renderable,
    PipelineStateDefs _def
)
{
    Shader::SetPipelineState(_renderable, _def);
    auto cbData = reinterpret_cast<CB_SolidColor*>(ConstantBufferAddress());
    cbData->Color = m_color;
}
