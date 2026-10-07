#include "Texture.h"
#include "Renderer.h"
#include "DDSLoad.h"

Texture::Texture()
{
    m_texture = nullptr;
    m_ddsLoader = nullptr;
}

Texture::~Texture()
{
    if (
        m_ddsLoader !=
        nullptr
        )
    {
        delete m_ddsLoader;
        m_ddsLoader = nullptr;
    }
}

void Texture::Initialize(
    wstring _filename,
    ID3D12DescriptorHeap* _descrHeap
)
{
    LoadTextureFromFile(
        _filename
    );

    CreateTexture();

    CreateShaderResourceView(
        _descrHeap
    );

    UploadTexture();
}

void Texture::LoadTextureFromFile(
    wstring _filename
)
{
    m_ddsLoader =
        new DDSLoad();

    m_ddsLoader->Load(
        _filename
    );
}

void Texture::CreateTexture()
{
    D3D12_RESOURCE_DESC
        textureDesc = {};

    textureDesc.MipLevels = 1;

    textureDesc.Format =
        m_ddsLoader
        ->GetFormat();

    textureDesc.Width =
        m_ddsLoader
        ->GetHeader()
        ->width;

    textureDesc.Height =
        m_ddsLoader
        ->GetHeader()
        ->height;

    textureDesc.Flags =
        D3D12_RESOURCE_FLAG_NONE;

    textureDesc.DepthOrArraySize = 1;

    textureDesc.SampleDesc.Count = 1;

    textureDesc.SampleDesc.Quality = 0;

    textureDesc.Dimension =
        D3D12_RESOURCE_DIMENSION_TEXTURE2D;

    auto heapProps =
        CD3DX12_HEAP_PROPERTIES(
            D3D12_HEAP_TYPE_DEFAULT
        );

    auto device =
        Renderer::GetInstance()
        .GetDevice()
        .Get();

    M_ASSERT(
        SUCCEEDED(
            device
            ->CreateCommittedResource(
                &heapProps,
                D3D12_HEAP_FLAG_NONE,
                &textureDesc,
                D3D12_RESOURCE_STATE_COPY_DEST,
                nullptr,
                IID_PPV_ARGS(
                    &m_texture
                )
            )
        ),
        "Failed to create committed texture resource."
    );
}

void Texture::CreateShaderResourceView(
    ID3D12DescriptorHeap* _descrHeap
)
{
    auto r =
        &Renderer::GetInstance();

    auto device =
        r->GetDevice()
        .Get();

    UINT descriptorSize =
        device
        ->GetDescriptorHandleIncrementSize(
            D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV
        );

    CD3DX12_CPU_DESCRIPTOR_HANDLE
        srvHandle(
            _descrHeap
            ->GetCPUDescriptorHandleForHeapStart(),
            1,
            descriptorSize
        );

    D3D12_SHADER_RESOURCE_VIEW_DESC
        srvDesc = {};

    srvDesc.Shader4ComponentMapping =
        D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;

    srvDesc.Format =
        m_ddsLoader
        ->GetFormat();

    srvDesc.ViewDimension =
        D3D12_SRV_DIMENSION_TEXTURE2D;

    srvDesc.Texture2D.MipLevels = 1;

    device
        ->CreateShaderResourceView(
            m_texture.Get(),
            &srvDesc,
            srvHandle
        );
}

void Texture::UploadTexture()
{
    ComPtr<ID3D12Resource>
        textureUploadHeap;

    const UINT64 uploadBufferSize =
        GetRequiredIntermediateSize(
            m_texture.Get(),
            0,
            1
        );

    auto heapProps =
        CD3DX12_HEAP_PROPERTIES(
            D3D12_HEAP_TYPE_UPLOAD
        );

    auto resDescr =
        CD3DX12_RESOURCE_DESC::Buffer(
            uploadBufferSize
        );

    auto r =
        &Renderer::GetInstance();

    auto device =
        r->GetDevice()
        .Get();

    auto res =
        device
        ->CreateCommittedResource(
            &heapProps,
            D3D12_HEAP_FLAG_NONE,
            &resDescr,
            D3D12_RESOURCE_STATE_GENERIC_READ,
            nullptr,
            IID_PPV_ARGS(
                &textureUploadHeap
            )
        );

    M_ASSERT(
        SUCCEEDED(res),
        "Failed to create texture upload heap."
    );

    D3D12_SUBRESOURCE_DATA
        textureData = {};

    textureData.pData =
        m_ddsLoader
        ->GetData();

    int blocksPerRow =
        m_ddsLoader
        ->GetHeader()
        ->width
        / 4;

    textureData.RowPitch =
        blocksPerRow * 8;

    textureData.SlicePitch =
        textureData.RowPitch
        *
        m_ddsLoader
        ->GetHeader()
        ->height;

    auto c =
        r->GetCommands();

    c->Reset();

    UpdateSubresources(
        c->GetCommandList()
        .Get(),
        m_texture.Get(),
        textureUploadHeap.Get(),
        0,
        0,
        1,
        &textureData
    );

    c->AddBarrier(
        m_texture.Get(),
        D3D12_RESOURCE_STATE_COPY_DEST,
        D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE
    );

    c->Close();

    c->Execute();

    r->WaitForPreviousFrame();
}

void Texture::SetPipelineState(
    ID3D12DescriptorHeap* _descrHeap
)
{
    auto r =
        &Renderer::GetInstance();

    UINT descriptorSize =
        r->GetDevice()
        ->GetDescriptorHandleIncrementSize(
            D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV
        );

    CD3DX12_GPU_DESCRIPTOR_HANDLE
        srvHandle(
            _descrHeap
            ->GetGPUDescriptorHandleForHeapStart(),
            1,
            descriptorSize
        );

    r->GetCommands()
        ->GetCommandList()
        ->SetGraphicsRootDescriptorTable(
            1,
            srvHandle
        );
}