#include "ShaderWindow.h"
#include "Texture.h"

ShaderWindow::ShaderWindow()
{
    SetShaderFile(L"Window.hlsl");
}

void ShaderWindow::CreatePipelineState()
{
    SetVertexType(&m_layout);
    SetInputElementDescs(m_layout.InputElementDescs);
    SetInputElemDescSize(_countof(m_layout.InputElementDescs));
    SetConstantBufferSize(sizeof(CB_Window));
    Shader::CreatePipelineState();
}

void ShaderWindow::CreateConstantBuffer(UINT64 _bufferSize)
{
    Shader::CreateConstantBuffer(sizeof(CB_Window));
}

void ShaderWindow::SetPipelineState(IRenderable* _renderable, PipelineStateDefs _def)
{
    Shader::SetPipelineState(_renderable, EN_PSD_TRANSPARENT);
    auto cb = reinterpret_cast<CB_Window*>(ConstantBufferAddress());
    cb->TextureIndex = _renderable->GetTexDiffuse() ? _renderable->GetTexDiffuse()->GetIndex() : -1;
}
