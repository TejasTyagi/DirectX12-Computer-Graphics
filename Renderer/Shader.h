#pragma once

#include "StandardIncludes.h"
#include "VertexStructs.h"

class Shader
{
public:
    Shader();

    virtual ~Shader()
    {}

    struct alignas(256) ConstantBuffer
    {
        XMFLOAT4X4 WVP;
        XMFLOAT4X4 World;
        XMFLOAT4X4 InvWorld;
    };

    ComPtr<ID3D12RootSignature>&
        GetRootSignature()
    {
        return m_rootSignature;
    }

    ComPtr<ID3D12PipelineState>&
        GetPipelineState()
    {
        return m_pipelineState;
    }

    ComPtr<ID3D12DescriptorHeap>&
        GetDescrHeap()
    {
        return m_descrHeap;
    }

    ConstantBuffer*
        GetConstantData() const
    {
        return m_constantData;
    }

    void SetInputElementDescs(
        D3D12_INPUT_ELEMENT_DESC*
        _inputElementDescs
    )
    {
        m_inputElementDescs =
            _inputElementDescs;
    }

    void SetInputElemDescSize(
        unsigned int _size
    )
    {
        m_inputElemDescSize =
            _size;
    }

    void SetShaderFile(
        LPCWSTR _shaderFile
    )
    {
        m_shaderFile =
            _shaderFile;
    }

    void SetConstantBufferSize(
        UINT64 _size
    )
    {
        m_constantBufferSize =
            _size;
    }

    UINT64 GetConstantBufferSize() const
    {
        return m_constantBufferSize;
    }

    void SetVertexType(
        VTX_Base* _vertexType
    )
    {
        m_vertexType =
            _vertexType;
    }

    VTX_Base* GetVertexType()
    {
        return m_vertexType;
    }

    void Initialize();

    virtual void SetPipelineState();

    unsigned int NextSRVIndex();

protected:
    virtual void CreatePipelineState();

    virtual void CreateConstantBuffer(
        UINT64 _bufferSize
    );

private:
    void CompileShaders();

    void CreateRootSignature();

    ComPtr<ID3D12RootSignature>
        m_rootSignature;

    ComPtr<ID3D12PipelineState>
        m_pipelineState;

    ComPtr<ID3DBlob>
        m_vertexShader;

    ComPtr<ID3DBlob>
        m_pixelShader;

    ComPtr<ID3D12DescriptorHeap>
        m_descrHeap;

    ComPtr<ID3D12Resource>
        m_constantBuffer;

    ConstantBuffer*
        m_constantData;

    UINT64 m_constantBufferSize;

    unsigned int m_srvIndex;

    D3D12_INPUT_ELEMENT_DESC*
        m_inputElementDescs;

    unsigned int
        m_inputElemDescSize;

    LPCWSTR m_shaderFile;

    VTX_Base* m_vertexType;
};