#include "Texture.h"
#include "Renderer.h"
#include "DDSLoad.h"

Texture::Texture()
{
    m_texture =
        nullptr;

    m_ddsLoader =
        nullptr;

    m_index =
        -1;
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
    string _filename,
    Shader* _shader
)
{
    wstring wFilenamestr(
        _filename.begin(),
        _filename.end()
    );

    LoadTextureFromFile(
        wFilenamestr
    );

    CreateTexture();

    CreateShaderResourceView(
        _shader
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

void Texture::CreateShaderResourceView(Shader* _shader)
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

    UINT srvIndex =
        _shader
        ->NextSRVIndex();

    CD3DX12_CPU_DESCRIPTOR_HANDLE
        srvHandle(
            _shader
            ->GetDescrHeap()
            ->GetCPUDescriptorHandleForHeapStart(),
            srvIndex,
            descriptorSize
        );

    m_index =
        srvIndex
        -
        1;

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

    UINT blocksPerRow =
        max(
            1u,
            (
                m_ddsLoader
                ->GetHeader()
                ->width + 3
                ) / 4
        );

    UINT blockSize = 16;

    if (
        m_ddsLoader
        ->GetFormat() ==
        DXGI_FORMAT_BC1_UNORM
        )
    {
        blockSize = 8;
    }

    textureData.RowPitch =
        static_cast<LONG_PTR>(
            static_cast<UINT64>(
                blocksPerRow
                )
            *
            static_cast<UINT64>(
                blockSize
                )
            );

    UINT blocksHigh =
        max(
            1u,
            (
                m_ddsLoader
                ->GetHeader()
                ->height + 3
                ) / 4
        );

    textureData.SlicePitch =
        static_cast<LONG_PTR>(
            static_cast<UINT64>(
                textureData.RowPitch
                )
            *
            static_cast<UINT64>(
                blocksHigh
                )
            );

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