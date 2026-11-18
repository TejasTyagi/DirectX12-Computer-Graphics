#pragma once

#include "StandardIncludes.h"

class Renderer : public Singleton<Renderer>
{
public:
    Renderer();
    virtual ~Renderer();

    ComPtr<ID3D12Device>& GetDevice()
    {
        return m_device;
    }

    static const UINT GetFrameCount()
    {
        return m_frameCount;
    }

    UINT GetFrameIndex() const
    {
        return m_frameIndex;
    }

    ComPtr<IDXGISwapChain3>& GetSwapChain()
    {
        return m_swapChain;
    }

    ComPtr<ID3D12DescriptorHeap>& GetRTVHeap()
    {
        return m_rtvHeap;
    }

    ComPtr<ID3D12Resource>*
        GetRenderTargets()
    {
        return m_renderTargets;
    }

    float* GetBGColor()
    {
        return m_bgColor;
    }

    CommandController* GetCommands()
    {
        return m_commands;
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

    void WaitForPreviousFrame();

    void Destroy();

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

    static const UINT m_frameCount = 2;

    ComPtr<IDXGIFactory4> m_factory;

    ComPtr<ID3D12Device> m_device;

    ComPtr<IDXGISwapChain3> m_swapChain;

    ComPtr<ID3D12DescriptorHeap> m_rtvHeap;

    ComPtr<ID3D12Resource>
        m_renderTargets[m_frameCount];

    ComPtr<ID3D12Fence> m_fence;

    CD3DX12_VIEWPORT m_viewport;

    CD3DX12_RECT m_scissorRect;

    UINT m_frameIndex;

    UINT m_rtvDescriptorSize;

    UINT64 m_fenceValue;

    HANDLE m_fenceEvent;

    bool m_initialized;

    float m_bgColor[4];

    CommandController* m_commands;

    ComPtr<ID3D12Resource>
        m_depthBuffer;

    ComPtr<ID3D12DescriptorHeap>
        m_dsvHeap;

};