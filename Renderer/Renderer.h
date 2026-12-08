#pragma once

#include "StandardIncludes.h"

class PostProcessor;

class Renderer : public Singleton<Renderer>
{
public:
    Renderer();

    virtual ~Renderer();

    static const UINT GetFrameCount()
    {
        return m_frameCount;
    }

    static const UINT GetSwapChainCount()
    {
        return m_swapChainCount;
    }

    static const UINT GetPostFrameCount()
    {
        return m_postFrameCount;
    }

    UINT GetFrameIndex() const
    {
        return m_frameIndex;
    }

    ComPtr<ID3D12Device>& GetDevice()
    {
        return m_device;
    }

    ComPtr<IDXGISwapChain3>& GetSwapChain()
    {
        return m_swapChain;
    }

    ComPtr<ID3D12DescriptorHeap>& GetRTVHeap()
    {
        return m_rtvHeap;
    }

    ComPtr<ID3D12Resource>* GetRenderTargets()
    {
        return m_renderTargets;
    }

    CommandController* GetCommands()
    {
        return m_commands;
    }

    float* GetBGColor()
    {
        return m_bgColor;
    }

    UINT GetRTVDescriptorSize() const
    {
        return m_rtvDescriptorSize;
    }

    void ConfigurePipeline(
        bool _userWarpDevice,
        HWND _hwnd,
        int _wWidth,
        int _wHeight
    );

    void CreateDepthBufferView(
        int _wWidth,
        int _wHeight
    );

    void Render(
        vector<IRenderable*>& _renderables,
        XMMATRIX _viewProj
    );

    void RenderFinal(vector<IRenderable*>& _opaque, IRenderable* _small,
        IRenderable* _window, XMMATRIX _viewProj);

    void Destroy();

    void WaitForPreviousFrame();

private:
    UINT EnableDebugLayer();

    void CreateDevice(
        bool _userWarpDevice
    );

    void GetHardwareAdapter(
        _In_ IDXGIFactory1* _factory,
        _Outptr_result_maybenull_
        IDXGIAdapter1** _adapter,
        bool _reqHighPerfAdapter = false
    );

    void CreateSwapChain(
        HWND _hwnd,
        int _wWidth,
        int _wHeight
    );

    void CreateRenderTargetView();

    void CreateFence();

    void CreateViewport(
        int _wWidth,
        int _wHeight
    );

    static const UINT m_postFrameCount = 1;

    static const UINT m_swapChainCount = 2;

    static const UINT m_frameCount =
        m_postFrameCount + m_swapChainCount;

    ComPtr<IDXGIFactory4> m_factory;

    ComPtr<ID3D12Device> m_device;

    ComPtr<IDXGISwapChain3> m_swapChain;

    ComPtr<ID3D12DescriptorHeap> m_rtvHeap;

    ComPtr<ID3D12Resource>
        m_renderTargets[m_frameCount];

    ComPtr<ID3D12Resource> m_depthBuffer;

    ComPtr<ID3D12DescriptorHeap> m_dsvHeap;

    ComPtr<ID3D12Fence> m_fence;

    CommandController* m_commands;

    CD3DX12_VIEWPORT m_viewport;

    CD3DX12_RECT m_scissorRect;

    UINT m_frameIndex;

    UINT m_rtvDescriptorSize;

    UINT64 m_fenceValue;

    HANDLE m_fenceEvent;

    bool m_initialized;

    float m_bgColor[4];

    PostProcessor* m_postProcessor;
};