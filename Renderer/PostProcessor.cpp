#include "PostProcessor.h"
#include "Renderer.h"

PostProcessor::PostProcessor()
{
    m_shader = nullptr;

    m_texRenderTarget = nullptr;

    m_rtvHandle = {};
}

PostProcessor::~PostProcessor()
{
    delete m_texRenderTarget;

    m_texRenderTarget = nullptr;

    delete m_shader;

    m_shader = nullptr;
}

void PostProcessor::Initialize()
{
    m_shader = new ShaderPostProcess();

    m_shader->Initialize();

    Mesh::Initialize(
        "Assets\\Models\\FSQuad.obj",
        m_shader
    );

    CreateRenderTargetView();
}

void PostProcessor::CreateRenderTargetView()
{
    auto& r =
        Renderer::GetInstance();

    auto device =
        r.GetDevice().Get();

    m_texRenderTarget =
        new Texture();

    m_texRenderTarget->Initialize(
        "",
        m_shader
    );

    m_rtvHandle =
        CD3DX12_CPU_DESCRIPTOR_HANDLE(
            r.GetRTVHeap()
            ->GetCPUDescriptorHandleForHeapStart(),
            Renderer::GetSwapChainCount(),
            r.GetRTVDescriptorSize()
        );

    device->CreateRenderTargetView(
        m_texRenderTarget->GetTexture().Get(),
        nullptr,
        m_rtvHandle
    );
}