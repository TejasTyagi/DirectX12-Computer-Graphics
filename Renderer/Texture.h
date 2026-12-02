#pragma once

#include "StandardIncludes.h"

class DDSLoad;

class Texture
{
public:
    Texture();

    virtual ~Texture();

	int GetIndex() const
	{
		return m_index;
	}

    ComPtr<ID3D12Resource>& GetTexture()
    {
        return m_texture;
    }

    void Initialize(
        string _filename,
        Shader* _shader
    );


protected:
    virtual void CreateTexture(
        UINT16 _arraySize = 1
    );

    virtual void CreateShaderResourceView(
        Shader* _shader,
        D3D12_SRV_DIMENSION _dimension =
        D3D12_SRV_DIMENSION_TEXTURE2D
    );

private:
    void LoadTextureFromFile(
        wstring _filename
    );

    void UploadTexture();

    DDSLoad* m_ddsLoader;

    ComPtr<ID3D12Resource>
        m_texture;

    int m_index;

    UINT16 m_arraySize;
};