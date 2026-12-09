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

    m_arraySize =
        1;
}

Texture::~Texture()
{
    if (
        m_ddsLoader !=
        nullptr
        )
    {
        delete m_ddsLoader;

        m_ddsLoader =
            nullptr;
    }
}

void Texture::Initialize(
    string _filename,
    Shader* _shader
)
{
    if (!_filename.empty())
    {
        wstring wFilenamestr(
            _filename.begin(),
            _filename.end()
        );

        LoadTextureFromFile(wFilenamestr);
    }

    CreateTexture(1);

    CreateShaderResourceView(_shader);

    UploadTexture();
}

void Texture::LoadTextureFromFile(
    wstring _filename
)
{
    m_ddsLoader =
        new DDSLoad();

    m_ddsLoader
        ->Load(
            _filename
        );
}
void Texture::CreateTexture(
    UINT16 _arraySize
)
{
    m_arraySize = _arraySize;

    D3D12_RESOURCE_DESC textureDesc = {};

    D3D12_CLEAR_VALUE clearValue = {};

    D3D12_CLEAR_VALUE* pClearValue = nullptr;

    D3D12_RESOURCE_STATES initialState =
        D3D12_RESOURCE_STATE_COPY_DEST;

    textureDesc.MipLevels = 1;

    if (m_ddsLoader == nullptr)
    {
        D3D12_RESOURCE_DESC backDesc =
            Renderer::GetInstance()
            .GetRenderTargets()[0]->GetDesc();

        WindowController& wc =
            WindowController::GetInstance();

        textureDesc.Format =
            DXGI_FORMAT_R8G8B8A8_UNORM;

        textureDesc.Width =
            backDesc.Width;

        textureDesc.Height =
            backDesc.Height;

        textureDesc.Flags =
            D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;

        clearValue.Format =
            textureDesc.Format;

        float* bg =
            Renderer::GetInstance().GetBGColor();

        clearValue.Color[0] = bg[0];
        clearValue.Color[1] = bg[1];
        clearValue.Color[2] = bg[2];
        clearValue.Color[3] = bg[3];

        pClearValue = &clearValue;

        initialState =
            D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
    }
    else
    {
        textureDesc.Format =
            m_ddsLoader->GetFormat();

        textureDesc.Width =
            m_ddsLoader->GetHeader()->width;

        textureDesc.Height =
            m_ddsLoader->GetHeader()->height;

        textureDesc.Flags =
            D3D12_RESOURCE_FLAG_NONE;
    }

    textureDesc.DepthOrArraySize =
        _arraySize;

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
        .GetDevice().Get();

    M_ASSERT(
        SUCCEEDED(
            device->CreateCommittedResource(
                &heapProps,
                D3D12_HEAP_FLAG_NONE,
                &textureDesc,
                initialState,
                pClearValue,
                IID_PPV_ARGS(&m_texture)
            )
        ),
        "Failed to create committed texture resource."
    );
}

void Texture::CreateShaderResourceView(
    Shader* _shader,
    D3D12_SRV_DIMENSION _dimension
)
{
    auto r =
        &Renderer::GetInstance();

    auto device =
        r->GetDevice().Get();

    UINT descriptorSize =
        device->GetDescriptorHandleIncrementSize(
            D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV
        );

    UINT srvIndex =
        _shader->NextSRVIndex();

    CD3DX12_CPU_DESCRIPTOR_HANDLE srvHandle(
        _shader->GetDescrHeap()
        ->GetCPUDescriptorHandleForHeapStart(),
        srvIndex,
        descriptorSize
    );

    m_index = srvIndex - 1;

    D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc = {};

    srvDesc.Shader4ComponentMapping =
        D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;

    srvDesc.Format =
        m_ddsLoader != nullptr
        ? m_ddsLoader->GetFormat()
        : DXGI_FORMAT_R8G8B8A8_UNORM;

    srvDesc.ViewDimension = _dimension;

    if (_dimension == D3D12_SRV_DIMENSION_TEXTURECUBE)
    {
        srvDesc.TextureCube.MipLevels = 1;
    }
    else
    {
        srvDesc.Texture2D.MipLevels = 1;
    }

    device->CreateShaderResourceView(
        m_texture.Get(),
        &srvDesc,
        srvHandle
    );
}

void Texture::UploadTexture()
{
    if (m_ddsLoader == nullptr)
    {
        return;
    }

    ComPtr<ID3D12Resource>
        textureUploadHeap;

    const UINT64 uploadBufferSize =
        GetRequiredIntermediateSize(
            m_texture.Get(),
            0,
            m_arraySize
        );

    auto heapProps =
        CD3DX12_HEAP_PROPERTIES(
            D3D12_HEAP_TYPE_UPLOAD
        );

    auto resDescr =
        CD3DX12_RESOURCE_DESC
        ::Buffer(
            uploadBufferSize
        );

    auto r =
        &Renderer
        ::GetInstance();

    auto device =
        r
        ->GetDevice()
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

    UINT64 width =
        m_ddsLoader
        ->GetHeader()
        ->width;

    UINT64 height =
        m_ddsLoader
        ->GetHeader()
        ->height;

    DXGI_FORMAT format =
        m_ddsLoader
        ->GetFormat();

    UINT64 rowPitch =
        0;

    UINT64 slicePitch =
        0;

    if (
        format == DXGI_FORMAT_BC1_UNORM
        ||
        format == DXGI_FORMAT_BC4_UNORM
        ||
        format == DXGI_FORMAT_BC4_SNORM
        )
    {
        UINT64 blocksWide =
            max<UINT64>(
                1,
                (width + 3) / 4
            );

        UINT64 blocksHigh =
            max<UINT64>(
                1,
                (height + 3) / 4
            );

        rowPitch =
            blocksWide
            *
            8;

        slicePitch =
            rowPitch
            *
            blocksHigh;
    }
    else if (
        format == DXGI_FORMAT_BC2_UNORM
        ||
        format == DXGI_FORMAT_BC3_UNORM
        ||
        format == DXGI_FORMAT_BC5_UNORM
        ||
        format == DXGI_FORMAT_BC5_SNORM
        )
    {
        UINT64 blocksWide =
            max<UINT64>(
                1,
                (width + 3) / 4
            );

        UINT64 blocksHigh =
            max<UINT64>(
                1,
                (height + 3) / 4
            );

        rowPitch =
            blocksWide
            *
            16;

        slicePitch =
            rowPitch
            *
            blocksHigh;
    }
    else if (
        format == DXGI_FORMAT_R8G8B8A8_UNORM
        ||
        format == DXGI_FORMAT_B8G8R8A8_UNORM
        )
    {
        rowPitch =
            width
            *
            4;

        slicePitch =
            rowPitch
            *
            height;
    }
    else
    {
        M_ASSERT(
            false,
            "Unsupported DDS texture format."
        );
    }

    vector<D3D12_SUBRESOURCE_DATA>
        textureData(
            m_arraySize
        );

    for (
        UINT i = 0;
        i < m_arraySize;
        ++i
        )
    {
        textureData[i].RowPitch =
            static_cast<LONG_PTR>(
                rowPitch
                );

        textureData[i].SlicePitch =
            static_cast<LONG_PTR>(
                slicePitch
                );

        textureData[i].pData =
            m_ddsLoader
            ->GetData()
            +
            (
                i
                *
                slicePitch
                );
    }

    auto c =
        r
        ->GetCommands();

    c->Reset();

    UpdateSubresources(
        c
        ->GetCommandList()
        .Get(),
        m_texture.Get(),
        textureUploadHeap.Get(),
        0,
        0,
        m_arraySize,
        textureData.data()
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