#include "Shader.h"
#include "Renderer.h"

Shader::Shader()
{
    m_rootSignature = nullptr;
    m_pipelineState = nullptr;
    m_vertexShader = nullptr;
    m_pixelShader = nullptr;
    m_constantBuffer = nullptr;
    m_constantData = nullptr;
    m_srvIndex = 0;
    m_shaderFile = nullptr;
    m_inputElemDescSize = 0;
    m_inputElementDescs = nullptr;
    m_constantBufferSize = 0;
    m_cbSizeAligned = 0;
    m_currentObjectIndex = 0;
    m_vertexType = nullptr;
}

unsigned int Shader::NextSRVIndex()
{
    m_srvIndex++;

    return m_srvIndex;
}

void Shader::Initialize()
{
    CompileShaders();

    CreateRootSignature();

    CreatePipelineState();

    CreateConstantBuffer(
        sizeof(ConstantBuffer)
    );
}

void Shader::CompileShaders()
{
#if defined(_DEBUG)
    UINT compileFlags =
        D3DCOMPILE_DEBUG |
        D3DCOMPILE_SKIP_OPTIMIZATION;
#else
    UINT compileFlags = 0;
#endif

    ComPtr<ID3DBlob> errorBlob;

    auto res =
        D3DCompileFromFile(
            m_shaderFile,
            nullptr,
            nullptr,
            "VSMain",
            "vs_5_0",
            compileFlags,
            0,
            &m_vertexShader,
            &errorBlob
        );

    if (FAILED(res))
    {
        if (errorBlob)
        {
            OutputDebugStringA(
                static_cast<const char*>(
                    errorBlob
                    ->GetBufferPointer()
                    )
            );
        }
    }

    M_ASSERT(
        SUCCEEDED(res),
        "Failed to compile vertex shader."
    );

    errorBlob.Reset();

    res =
        D3DCompileFromFile(
            m_shaderFile,
            nullptr,
            nullptr,
            "PSMain",
            "ps_5_0",
            compileFlags,
            0,
            &m_pixelShader,
            &errorBlob
        );

    if (FAILED(res))
    {
        if (errorBlob)
        {
            OutputDebugStringA(
                static_cast<const char*>(
                    errorBlob
                    ->GetBufferPointer()
                    )
            );
        }
    }

    M_ASSERT(
        SUCCEEDED(res),
        "Failed to compile pixel shader."
    );
}

void Shader::CreateRootSignature()
{
    ComPtr<ID3DBlob> signature;
    ComPtr<ID3DBlob> error;

    CD3DX12_ROOT_PARAMETER
        rootParameters[2] =
    {
        {},
        {}
    };

    CD3DX12_DESCRIPTOR_RANGE
        srvRange = {};

    srvRange.Init(
        D3D12_DESCRIPTOR_RANGE_TYPE_SRV,
        MAX_TEXTURES,
        0
    );

    rootParameters[0]
        .InitAsConstantBufferView(
            0
        );

    rootParameters[1]
        .InitAsDescriptorTable(
            1,
            &srvRange,
            D3D12_SHADER_VISIBILITY_PIXEL
        );

    D3D12_STATIC_SAMPLER_DESC
        sampler = {};

    sampler.Filter =
        D3D12_FILTER_MIN_MAG_MIP_POINT;

    sampler.AddressU =
        D3D12_TEXTURE_ADDRESS_MODE_WRAP;

    sampler.AddressV =
        D3D12_TEXTURE_ADDRESS_MODE_WRAP;

    sampler.AddressW =
        D3D12_TEXTURE_ADDRESS_MODE_WRAP;

    sampler.ShaderRegister =
        0;

    sampler.ShaderVisibility =
        D3D12_SHADER_VISIBILITY_PIXEL;

    CD3DX12_ROOT_SIGNATURE_DESC
        rootSignatureDesc = {};

    rootSignatureDesc.Init(
        _countof(rootParameters),
        rootParameters,
        1,
        &sampler,
        D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT
    );

    auto res =
        D3D12SerializeRootSignature(
            &rootSignatureDesc,
            D3D_ROOT_SIGNATURE_VERSION_1,
            &signature,
            &error
        );

    M_ASSERT(
        SUCCEEDED(res),
        error
        ?
        static_cast<const char*>(
            error->GetBufferPointer()
            )
        :
        "Failed to serialize root signature."
    );

    auto device =
        Renderer::GetInstance()
        .GetDevice()
        .Get();

    res =
        device
        ->CreateRootSignature(
            0,
            signature
            ->GetBufferPointer(),
            signature
            ->GetBufferSize(),
            IID_PPV_ARGS(
                &m_rootSignature
            )
        );

    M_ASSERT(
        SUCCEEDED(res),
        "Failed to create root signature."
    );
}

void Shader::CreatePipelineState()
{
    D3D12_DEPTH_STENCIL_DESC
        dsDesc =
    {};

    dsDesc.DepthEnable =
        TRUE;

    dsDesc.DepthWriteMask =
        D3D12_DEPTH_WRITE_MASK_ALL;

    dsDesc.DepthFunc =
        D3D12_COMPARISON_FUNC_LESS;

    dsDesc.StencilEnable =
        FALSE;



    D3D12_GRAPHICS_PIPELINE_STATE_DESC
        psoDesc = {};

    psoDesc.InputLayout =
    {
        m_inputElementDescs,
        m_inputElemDescSize
    };

    psoDesc.pRootSignature =
        m_rootSignature.Get();

    psoDesc.VS =
        CD3DX12_SHADER_BYTECODE(
            m_vertexShader.Get()
        );

    psoDesc.PS =
        CD3DX12_SHADER_BYTECODE(
            m_pixelShader.Get()
        );

    psoDesc.RasterizerState =
        CD3DX12_RASTERIZER_DESC(
            D3D12_DEFAULT
        );

    psoDesc.BlendState =
        CD3DX12_BLEND_DESC(
            D3D12_DEFAULT
        );

    psoDesc.DepthStencilState =
        dsDesc;

    psoDesc.DSVFormat =
        DXGI_FORMAT_D32_FLOAT;

    //psoDesc.DepthStencilState.DepthEnable =
    //    FALSE;

    //psoDesc.DepthStencilState.StencilEnable =
    //    FALSE;

    psoDesc.SampleMask =
        UINT_MAX;

    psoDesc.PrimitiveTopologyType =
        D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;

    psoDesc.NumRenderTargets =
        1;

    psoDesc.RTVFormats[0] =
        DXGI_FORMAT_R8G8B8A8_UNORM;

    psoDesc.SampleDesc.Count =
        1;

    auto device =
        Renderer::GetInstance()
        .GetDevice()
        .Get();

    auto res =
        device
        ->CreateGraphicsPipelineState(
            &psoDesc,
            IID_PPV_ARGS(
                &m_pipelineState
            )
        );

    M_ASSERT(
        SUCCEEDED(res),
        "Failed to create graphics pipeline state"
    );
}

void Shader::CreateConstantBuffer(
    UINT64 _bufferSize
)
{
    auto r =
        &Renderer::GetInstance();

    auto device =
        r->GetDevice()
        .Get();

    const UINT64 cbSizeAligned =
        Align256(
            static_cast<UINT>(
                _bufferSize
                )
        );

    m_cbSizeAligned =
        cbSizeAligned;

    const UINT64 totalSize =
        cbSizeAligned
        *
        r->GetFrameCount()
        *
        MAX_OBJECTS;

    const CD3DX12_HEAP_PROPERTIES
        constantBufferHeapProps(
            D3D12_HEAP_TYPE_UPLOAD
        );

    const CD3DX12_RESOURCE_DESC
        constantBufferDesc =
        CD3DX12_RESOURCE_DESC::Buffer(
            totalSize
        );

    M_ASSERT(
        SUCCEEDED(
            device
            ->CreateCommittedResource(
                &constantBufferHeapProps,
                D3D12_HEAP_FLAG_NONE,
                &constantBufferDesc,
                D3D12_RESOURCE_STATE_GENERIC_READ,
                nullptr,
                IID_PPV_ARGS(
                    &m_constantBuffer
                )
            )
        ),
        "Failed to commit constant buffer resource."
    );

    D3D12_DESCRIPTOR_HEAP_DESC
        heapDesc = {};

    heapDesc.NumDescriptors =
        MAX_TEXTURES;

    heapDesc.Type =
        D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;

    heapDesc.Flags =
        D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;

    M_ASSERT(
        SUCCEEDED(
            device
            ->CreateDescriptorHeap(
                &heapDesc,
                IID_PPV_ARGS(
                    &m_descrHeap
                )
            )
        ),
        "Failed to create descriptor heap."
    );

    CD3DX12_RANGE readRange(
        0,
        0
    );

    M_ASSERT(
        SUCCEEDED(
            m_constantBuffer
            ->Map(
                0,
                &readRange,
                reinterpret_cast<void**>(
                    &m_constantData
                    )
            )
        ),
        "Failed to map constant buffer."
    );
}

UINT64 Shader::ConstantBufferOffset()
{
    auto r =
        &Renderer::GetInstance();

    return
        (
            r->GetFrameIndex()
            *
            MAX_OBJECTS
            *
            m_cbSizeAligned
            )
        +
        (
            m_currentObjectIndex
            *
            m_cbSizeAligned
            );
}

BYTE* Shader::ConstantBufferAddress()
{
    return
        reinterpret_cast<BYTE*>(
            m_constantData
            )
        +
        ConstantBufferOffset();
}

void Shader::BindObjectCB()
{
    auto r =
        &Renderer::GetInstance();

    D3D12_GPU_VIRTUAL_ADDRESS
        address =
        m_constantBuffer
        ->GetGPUVirtualAddress()
        +
        ConstantBufferOffset();

    r->GetCommands()
        ->GetCommandList()
        ->SetGraphicsRootConstantBufferView(
            0,
            address
        );
}

void Shader::SetPipelineState(IRenderable* _renderable)
{
    auto r =
        &Renderer::GetInstance();

    auto c =
        r->GetCommands()
        ->GetCommandList()
        .Get();

    c->SetPipelineState(
        m_pipelineState.Get()
    );

    c->SetGraphicsRootSignature(
        m_rootSignature.Get()
    );

    ID3D12DescriptorHeap*
        heaps[] =
    {
        m_descrHeap.Get()
    };

    c->SetDescriptorHeaps(
        _countof(heaps),
        heaps
    );

    UINT descriptorSize =
        r->GetDevice()
        ->GetDescriptorHandleIncrementSize(
            D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV
        );

    CD3DX12_GPU_DESCRIPTOR_HANDLE
        srvHandle(
            m_descrHeap
            ->GetGPUDescriptorHandleForHeapStart(),
            1,
            descriptorSize
        );

    c->SetGraphicsRootDescriptorTable(
        1,
        srvHandle
    );
}