#pragma once

#include "StandardIncludes.h"

class DDSLoad;

class Texture
{
public:
    Texture();
    virtual ~Texture();

    void Initialize(
        wstring _filename,
        ID3D12DescriptorHeap* _descrHeap
    );

    void SetPipelineState(
        ID3D12DescriptorHeap* _descrHeap
    );

private:
    void LoadTextureFromFile(
        wstring _filename
    );

    void CreateTexture();

    void CreateShaderResourceView(
        ID3D12DescriptorHeap* _descrHeap
    );

    void UploadTexture();

    DDSLoad* m_ddsLoader;

    ComPtr<ID3D12Resource>
        m_texture;
};