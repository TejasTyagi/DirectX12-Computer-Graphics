#pragma once

#include "StandardIncludes.h"
#include "Mesh.h"
#include "ShaderPostProcess.h"
#include "Texture.h"

class PostProcessor : public Mesh
{
public:
    PostProcessor();

    virtual ~PostProcessor();

    void SetTexRenderTarget(
        Texture* _texture
    )
    {
        m_texRenderTarget = _texture;
    }

    Texture* GetTexRenderTarget()
    {
        return m_texRenderTarget;
    }

    D3D12_CPU_DESCRIPTOR_HANDLE GetRTVHandle()
    {
        return m_rtvHandle;
    }

    void Initialize();

private:
    void CreateRenderTargetView();

    ShaderPostProcess* m_shader;

    Texture* m_texRenderTarget;

    CD3DX12_CPU_DESCRIPTOR_HANDLE m_rtvHandle;
};