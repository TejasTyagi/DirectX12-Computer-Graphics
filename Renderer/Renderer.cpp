#include "Renderer.h"
#include "CommandController.h"
#include "FontController.h"
#include "PostProcessor.h"

Renderer::Renderer()
{
    m_factory = nullptr;
    m_device = nullptr;
    m_swapChain = nullptr;
    m_rtvHeap = nullptr;
    m_dsvHeap = nullptr;
    m_depthBuffer = nullptr;
    m_postProcessor = nullptr;

    for (int count = 0; count < m_frameCount; count++)
    {
        m_renderTargets[count] = nullptr;
    }

    m_fence = nullptr;
    m_fenceEvent = nullptr;
    m_fenceValue = 0;

    m_frameIndex = 0;
    m_rtvDescriptorSize = 0;

    m_initialized = false;

    memset(
        m_bgColor,
        0,
        sizeof(float) * 4
    );

    m_viewport = {};
    m_scissorRect = {};

    m_commands = nullptr;
}

Renderer::~Renderer()
{
    Destroy();
}

void Renderer::ConfigurePipeline(
    bool _userWarpDevice,
    HWND _hwnd,
    int _wWidth,
    int _wHeight
)
{
    UINT dxgiFactoryFlags =
        EnableDebugLayer();

    M_ASSERT(
        SUCCEEDED(
            CreateDXGIFactory2(
                dxgiFactoryFlags,
                IID_PPV_ARGS(&m_factory)
            )
        ),
        "Create DXGI factory failed"
    );

    CreateDevice(
        _userWarpDevice
    );

    m_commands =
        new CommandController();

    m_commands->Create(
        m_device.Get()
    );

    CreateSwapChain(
        _hwnd,
        _wWidth,
        _wHeight
    );

    CreateRenderTargetView();

    const auto backDesc = m_renderTargets[0]->GetDesc();
    _wWidth = static_cast<int>(backDesc.Width);
    _wHeight = static_cast<int>(backDesc.Height);

    CreateDepthBufferView(
        _wWidth,
        _wHeight
    );

    CreateFence();

    CreateViewport(
        _wWidth,
        _wHeight
    );

    m_postProcessor = new PostProcessor();

    m_postProcessor->Initialize();

    m_factory->MakeWindowAssociation(
        _hwnd,
        DXGI_MWA_NO_ALT_ENTER
    );

    m_initialized = true;
}

void Renderer::CreateViewport(
    int _wWidth,
    int _wHeight
)
{
    m_viewport =
        CD3DX12_VIEWPORT(
            0.0f,
            0.0f,
            static_cast<float>(_wWidth),
            static_cast<float>(_wHeight)
        );

    m_scissorRect =
        CD3DX12_RECT(
            0,
            0,
            static_cast<LONG>(_wWidth),
            static_cast<LONG>(_wHeight)
        );
}

UINT Renderer::EnableDebugLayer()
{
    UINT dxgiFactoryFlags = 0;

#if defined(_DEBUG)

    ComPtr<ID3D12Debug> debugController;

    if (
        SUCCEEDED(
            D3D12GetDebugInterface(
                IID_PPV_ARGS(&debugController)
            )
        )
        )
    {
        debugController->EnableDebugLayer();

        dxgiFactoryFlags |=
            DXGI_CREATE_FACTORY_DEBUG;
    }

#endif

    return dxgiFactoryFlags;
}

void Renderer::CreateDevice(
    bool _userWarpDevice
)
{
    if (_userWarpDevice)
    {
        ComPtr<IDXGIAdapter> warpAdapter;

        M_ASSERT(
            SUCCEEDED(
                m_factory->EnumWarpAdapter(
                    IID_PPV_ARGS(&warpAdapter)
                )
            ),
            "Enum warp adapter failed"
        );

        M_ASSERT(
            SUCCEEDED(
                D3D12CreateDevice(
                    warpAdapter.Get(),
                    D3D_FEATURE_LEVEL_11_0,
                    IID_PPV_ARGS(&m_device)
                )
            ),
            "Create warp device failed"
        );
    }
    else
    {
        ComPtr<IDXGIAdapter1> hardwareAdapter;

        GetHardwareAdapter(
            m_factory.Get(),
            &hardwareAdapter
        );

        M_ASSERT(
            SUCCEEDED(
                D3D12CreateDevice(
                    hardwareAdapter.Get(),
                    D3D_FEATURE_LEVEL_11_0,
                    IID_PPV_ARGS(&m_device)
                )
            ),
            "Create hardware device failed"
        );
    }
}

void Renderer::GetHardwareAdapter(
    _In_ IDXGIFactory1* _factory,
    _Outptr_result_maybenull_
    IDXGIAdapter1** _adapter,
    bool _reqHighPerfAdapter
)
{
    *_adapter = nullptr;

    ComPtr<IDXGIAdapter1> adapter;

    ComPtr<IDXGIFactory6> factory6;

    if (
        SUCCEEDED(
            _factory->QueryInterface(
                IID_PPV_ARGS(&factory6)
            )
        )
        )
    {
        DXGI_GPU_PREFERENCE gpuPref =
            DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE;

        if (!_reqHighPerfAdapter)
        {
            gpuPref =
                DXGI_GPU_PREFERENCE_UNSPECIFIED;
        }

        for (
            UINT adapterIndex = 0;
            SUCCEEDED(
                factory6->EnumAdapterByGpuPreference(
                    adapterIndex,
                    gpuPref,
                    IID_PPV_ARGS(&adapter)
                )
            );
            ++adapterIndex
            )
        {
            DXGI_ADAPTER_DESC1 desc;

            adapter->GetDesc1(
                &desc
            );

            if (
                desc.Flags &
                DXGI_ADAPTER_FLAG_SOFTWARE
                )
            {
                continue;
            }

            if (
                SUCCEEDED(
                    D3D12CreateDevice(
                        adapter.Get(),
                        D3D_FEATURE_LEVEL_11_0,
                        _uuidof(ID3D12Device),
                        nullptr
                    )
                )
                )
            {
                break;
            }
        }
    }

    if (adapter.Get() == nullptr)
    {
        for (
            UINT adapterIndex = 0;
            SUCCEEDED(
                _factory->EnumAdapters1(
                    adapterIndex,
                    &adapter
                )
            );
            ++adapterIndex
            )
        {
            DXGI_ADAPTER_DESC1 desc;

            adapter->GetDesc1(
                &desc
            );

            if (
                desc.Flags &
                DXGI_ADAPTER_FLAG_SOFTWARE
                )
            {
                continue;
            }

            if (
                SUCCEEDED(
                    D3D12CreateDevice(
                        adapter.Get(),
                        D3D_FEATURE_LEVEL_11_0,
                        _uuidof(ID3D12Device),
                        nullptr
                    )
                )
                )
            {
                break;
            }
        }
    }

    *_adapter =
        adapter.Detach();
}

void Renderer::CreateSwapChain(
    HWND _hwnd,
    int _wWidth,
    int _wHeight
)
{
    DXGI_SWAP_CHAIN_DESC1 swapChainDesc = {};

    swapChainDesc.BufferCount =
        m_swapChainCount;

    swapChainDesc.Flags =
        DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;

    swapChainDesc.Width =
        _wWidth;

    swapChainDesc.Height =
        _wHeight;

    swapChainDesc.Format =
        DXGI_FORMAT_R8G8B8A8_UNORM;

    swapChainDesc.BufferUsage =
        DXGI_USAGE_RENDER_TARGET_OUTPUT;

    swapChainDesc.SwapEffect =
        DXGI_SWAP_EFFECT_FLIP_DISCARD;

    swapChainDesc.SampleDesc.Count = 1;

    ComPtr<IDXGISwapChain1> swapChain;

    M_ASSERT(
        SUCCEEDED(
            m_factory->CreateSwapChainForHwnd(
                m_commands->GetCommandQueue().Get(),
                _hwnd,
                &swapChainDesc,
                nullptr,
                nullptr,
                &swapChain
            )
        ),
        "Failed to create swap chain."
    );

    M_ASSERT(
        SUCCEEDED(
            swapChain.As(&m_swapChain)
        ),
        "Casting swap chain failed."
    );

    m_frameIndex =
        m_swapChain->GetCurrentBackBufferIndex();
}

void Renderer::CreateRenderTargetView()
{
    D3D12_DESCRIPTOR_HEAP_DESC rtvHeapDesc = {};

    rtvHeapDesc.NumDescriptors =
        m_swapChainCount + m_postFrameCount;

    rtvHeapDesc.Type =
        D3D12_DESCRIPTOR_HEAP_TYPE_RTV;

    rtvHeapDesc.Flags =
        D3D12_DESCRIPTOR_HEAP_FLAG_NONE;

    M_ASSERT(
        SUCCEEDED(
            m_device->CreateDescriptorHeap(
                &rtvHeapDesc,
                IID_PPV_ARGS(&m_rtvHeap)
            )
        ),
        "Failed to create descriptor heap."
    );

    m_rtvDescriptorSize =
        m_device->GetDescriptorHandleIncrementSize(
            D3D12_DESCRIPTOR_HEAP_TYPE_RTV
        );

    CD3DX12_CPU_DESCRIPTOR_HANDLE rtvHandle(
        m_rtvHeap->GetCPUDescriptorHandleForHeapStart()
    );

    for (UINT n = 0; n < m_swapChainCount; n++)
    {
        M_ASSERT(
            SUCCEEDED(
                m_swapChain->GetBuffer(
                    n,
                    IID_PPV_ARGS(&m_renderTargets[n])
                )
            ),
            "Swapchain get back buffer failed."
        );

        m_device->CreateRenderTargetView(
            m_renderTargets[n].Get(),
            nullptr,
            rtvHandle
        );

        rtvHandle.Offset(
            1,
            m_rtvDescriptorSize
        );
    }
}

void Renderer::CreateDepthBufferView(
    int _wWidth,
    int _wHeight
)
{
    D3D12_DESCRIPTOR_HEAP_DESC dsvHeapDesc = {};

    dsvHeapDesc.NumDescriptors = 1;

    dsvHeapDesc.Type =
        D3D12_DESCRIPTOR_HEAP_TYPE_DSV;

    dsvHeapDesc.Flags =
        D3D12_DESCRIPTOR_HEAP_FLAG_NONE;

    M_ASSERT(
        SUCCEEDED(
            m_device->CreateDescriptorHeap(
                &dsvHeapDesc,
                IID_PPV_ARGS(&m_dsvHeap)
            )
        ),
        "Failed to create depth buffer descriptor heap."
    );

    const auto backDesc = m_renderTargets[0]->GetDesc();
    D3D12_RESOURCE_DESC depthDesc = {};

    depthDesc.Dimension =
        D3D12_RESOURCE_DIMENSION_TEXTURE2D;

    depthDesc.Width = backDesc.Width;

    depthDesc.Height = backDesc.Height;

    depthDesc.DepthOrArraySize = 1;

    depthDesc.MipLevels = 1;

    depthDesc.Format =
        DXGI_FORMAT_D32_FLOAT;

    depthDesc.SampleDesc.Count = 1;

    depthDesc.Layout =
        D3D12_TEXTURE_LAYOUT_UNKNOWN;

    depthDesc.Flags =
        D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL | D3D12_RESOURCE_FLAG_DENY_SHADER_RESOURCE;

    D3D12_CLEAR_VALUE depthClear = {};

    depthClear.Format =
        DXGI_FORMAT_D32_FLOAT;

    depthClear.DepthStencil.Depth = 1.0f;

    depthClear.DepthStencil.Stencil = 0;

    CD3DX12_HEAP_PROPERTIES props(
        D3D12_HEAP_TYPE_DEFAULT
    );

    M_ASSERT(
        SUCCEEDED(
            m_device->CreateCommittedResource(
                &props,
                D3D12_HEAP_FLAG_NONE,
                &depthDesc,
                D3D12_RESOURCE_STATE_DEPTH_WRITE,
                &depthClear,
                IID_PPV_ARGS(&m_depthBuffer)
            )
        ),
        "Failed to create depth buffer committed resource."
    );

    D3D12_DEPTH_STENCIL_VIEW_DESC dsvDesc = {};

    dsvDesc.Format =
        DXGI_FORMAT_D32_FLOAT;

    dsvDesc.ViewDimension =
        D3D12_DSV_DIMENSION_TEXTURE2D;

    m_device->CreateDepthStencilView(
        m_depthBuffer.Get(),
        &dsvDesc,
        m_dsvHeap->GetCPUDescriptorHandleForHeapStart()
    );
}

void Renderer::CreateFence()
{
    M_ASSERT(
        SUCCEEDED(
            m_device->CreateFence(
                0,
                D3D12_FENCE_FLAG_NONE,
                IID_PPV_ARGS(&m_fence)
            )
        ),
        "Failed to create fence."
    );

    m_fenceValue = 1;

    m_fenceEvent =
        CreateEvent(
            nullptr,
            FALSE,
            FALSE,
            nullptr
        );

    M_ASSERT(
        m_fenceEvent != nullptr,
        "Failed to create fence event."
    );
}

void Renderer::Render(
    vector<IRenderable*>& _renderables,
    XMMATRIX _viewProj
)
{
    if (!m_initialized)
    {
        return;
    }

    m_postProcessor->GetShader()
        ->ResetCurrentObjectIndex();

    ID3D12Resource* sceneTexRes =
        m_postProcessor->GetTexRenderTarget()
        ->GetTexture().Get();

    auto c =
        m_commands->GetCommandList().Get();

    auto dsvHandle =
        m_dsvHeap->GetCPUDescriptorHandleForHeapStart();

    auto rtvHandle =
        m_postProcessor->GetRTVHandle();

    m_commands->Reset();

    m_commands->AddBarrier(
        sceneTexRes,
        D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
        D3D12_RESOURCE_STATE_RENDER_TARGET
    );

    c->OMSetRenderTargets(
        1,
        &rtvHandle,
        FALSE,
        &dsvHandle
    );

    c->ClearRenderTargetView(
        rtvHandle,
        m_bgColor,
        0,
        nullptr
    );

    c->ClearDepthStencilView(
        dsvHandle,
        D3D12_CLEAR_FLAG_DEPTH,
        1.0f,
        0,
        0,
        nullptr
    );

    c->IASetPrimitiveTopology(
        D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST
    );

    c->RSSetViewports(
        1,
        &m_viewport
    );

    c->RSSetScissorRects(
        1,
        &m_scissorRect
    );

    for (auto& renderable : _renderables)
    {
        Shader* s =
            renderable->GetShader();

        s->SetPipelineState(renderable);

        s->BindObjectCB();

        renderable->Render(_viewProj);

        s->IncrementCurrentObjectIndex();
    }

    m_commands->AddBarrier(
        sceneTexRes,
        D3D12_RESOURCE_STATE_RENDER_TARGET,
        D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE
    );

    m_commands->AddBarrier(
        m_renderTargets[m_frameIndex].Get(),
        D3D12_RESOURCE_STATE_PRESENT,
        D3D12_RESOURCE_STATE_RENDER_TARGET
    );

    CD3DX12_CPU_DESCRIPTOR_HANDLE backBufferRTV(
        m_rtvHeap->GetCPUDescriptorHandleForHeapStart(),
        m_frameIndex,
        m_rtvDescriptorSize
    );

    c->OMSetRenderTargets(
        1,
        &backBufferRTV,
        FALSE,
        nullptr
    );

    c->RSSetViewports(
        1,
        &m_viewport
    );

    c->RSSetScissorRects(
        1,
        &m_scissorRect
    );

    Shader* postShader =
        m_postProcessor->GetShader();

    postShader->SetPipelineState(
        m_postProcessor
    );

    postShader->BindObjectCB();

    m_postProcessor->Render(
        XMMatrixIdentity()
    );

    m_commands->AddBarrier(
        m_renderTargets[m_frameIndex].Get(),
        D3D12_RESOURCE_STATE_RENDER_TARGET,
        D3D12_RESOURCE_STATE_PRESENT
    );

    m_commands->Close();

    m_commands->Execute();

    M_ASSERT(
        SUCCEEDED(
            m_swapChain->Present(
                0,
                DXGI_PRESENT_ALLOW_TEARING
            )
        ),
        "Failed to present swapchain."
    );

    WaitForPreviousFrame();
}

void Renderer::Destroy()
{
    if (!m_initialized)
    {
        return;
    }

    WaitForPreviousFrame();

    CloseHandle(m_fenceEvent);

    delete m_postProcessor;

    m_postProcessor = nullptr;

    delete m_commands;

    m_commands = nullptr;

    m_initialized = false;
}
void Renderer::WaitForPreviousFrame()
{
    const UINT64 fence =
        m_fenceValue;

    M_ASSERT(
        SUCCEEDED(
            m_commands->GetCommandQueue()->Signal(
                m_fence.Get(),
                fence
            )
        ),
        "Failed to signal fence."
    );

    m_fenceValue++;

    if (m_fence->GetCompletedValue() < fence)
    {
        M_ASSERT(
            SUCCEEDED(
                m_fence->SetEventOnCompletion(
                    fence,
                    m_fenceEvent
                )
            ),
            "Failed to set fence event."
        );

        WaitForSingleObject(
            m_fenceEvent,
            INFINITE
        );
    }

    m_frameIndex =
        m_swapChain->GetCurrentBackBufferIndex();
}

void Renderer::RenderFinal(vector<IRenderable*>& _opaque, IRenderable* _small,
    IRenderable* _window, XMMATRIX _viewProj)
{
    if (!m_initialized) return;
    auto c = m_commands->GetCommandList().Get();
    auto dsv = m_dsvHeap->GetCPUDescriptorHandleForHeapStart();
    CD3DX12_CPU_DESCRIPTOR_HANDLE back(m_rtvHeap->GetCPUDescriptorHandleForHeapStart(),
        m_frameIndex, m_rtvDescriptorSize);
    auto* buffer = m_renderTargets[m_frameIndex].Get();
    const float clear[4] = { 0, 0, 0, 0 };
    m_commands->Reset();
    m_commands->AddBarrier(buffer, D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
    c->OMSetRenderTargets(1, &back, FALSE, &dsv);
    c->ClearRenderTargetView(back, clear, 0, nullptr);
    c->ClearDepthStencilView(dsv, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, nullptr);
    c->RSSetViewports(1, &m_viewport);
    c->RSSetScissorRects(1, &m_scissorRect);
    auto draw = [&](IRenderable* object, XMMATRIX vp)
    {
        Shader* shader = object->GetShader();
        shader->SetPipelineState(object);
        shader->BindObjectCB();
        object->Render(vp);
        shader->IncrementCurrentObjectIndex();
    };
    for (auto* object : _opaque) draw(object, _viewProj);
    if (_small)
    {
        auto* scene = m_postProcessor->GetTexRenderTarget()->GetTexture().Get();
        auto target = m_postProcessor->GetRTVHandle();
        m_commands->AddBarrier(scene, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);
        c->OMSetRenderTargets(1, &target, FALSE, &dsv);
        c->ClearRenderTargetView(target, clear, 0, nullptr);
        draw(_small, _viewProj);
        m_commands->AddBarrier(scene, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        c->OMSetRenderTargets(1, &back, FALSE, nullptr);
        m_postProcessor->GetShader()->ResetCurrentObjectIndex();
        draw(m_postProcessor, XMMatrixIdentity());
    }
    if (_window)
    {
        c->OMSetRenderTargets(1, &back, FALSE, &dsv);
        draw(_window, _viewProj);
    }
    m_commands->AddBarrier(buffer, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
    m_commands->Close();
    m_commands->Execute();
    M_ASSERT(SUCCEEDED(m_swapChain->Present(0, DXGI_PRESENT_ALLOW_TEARING)), "Present failed.");
    WaitForPreviousFrame();
}
