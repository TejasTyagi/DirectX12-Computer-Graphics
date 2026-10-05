#pragma once

class Shader;

using namespace DirectX;

class IRenderable
{
public:
    IRenderable()
    {
        m_shader = nullptr;
    }

    Shader* GetShader()
    {
        return m_shader;
    }

    void SetShader(
        Shader* _shader)
    {
        m_shader = _shader;
    }

    virtual void Render(
        ID3D12GraphicsCommandList* _commandList,
        XMMATRIX _viewProj
    ) = 0;

private:
    Shader* m_shader;
};