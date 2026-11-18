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

    void Initialize(
        string _filename,
        Shader* _shader
    );

private:
    void LoadTextureFromFile(
        wstring _filename
    );

    void CreateTexture();

    void CreateShaderResourceView(
        Shader* _shader
    );

    void UploadTexture();

    DDSLoad* m_ddsLoader;

    ComPtr<ID3D12Resource>
        m_texture;

	int m_index;
};