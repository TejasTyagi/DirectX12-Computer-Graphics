#pragma once

#include "StandardIncludes.h"

enum VertexTypes
{
    EN_VT_POS = 0,
    EN_VT_POSCOLTEX,
    EN_VT_POSNRMTEX,
    EN_VT_POSNRMTEXTANBIT
};

struct VTX_Base
{
public:
    virtual VertexTypes GetVertexType() = 0;
};

struct VTX_Pos : VTX_Base
{
    virtual VertexTypes GetVertexType() override
    {
        return EN_VT_POS;
    }

    D3D12_INPUT_ELEMENT_DESC InputElementDescs[1] =
    {
        {
            "POSITION",
            0,
            DXGI_FORMAT_R32G32B32_FLOAT,
            0,
            0,
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
            0
        }
    };
};

struct VTX_PosColorTex : VTX_Base
{
    virtual VertexTypes GetVertexType() override
    {
        return EN_VT_POSCOLTEX;
    }

    D3D12_INPUT_ELEMENT_DESC InputElementDescs[3] =
    {
        {
            "POSITION",
            0,
            DXGI_FORMAT_R32G32B32_FLOAT,
            0,
            0,
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
            0
        },

        {
            "COLOR",
            0,
            DXGI_FORMAT_R32G32B32A32_FLOAT,
            0,
            12,
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
            0
        },

        {
            "TEXCOORD",
            0,
            DXGI_FORMAT_R32G32_FLOAT,
            0,
            28,
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
            0
        }
    };
};

struct VTX_PosNormTex : VTX_Base
{
    virtual VertexTypes GetVertexType() override
    {
        return EN_VT_POSNRMTEX;
    }

    D3D12_INPUT_ELEMENT_DESC InputElementDescs[3] =
    {
        {
            "POSITION",
            0,
            DXGI_FORMAT_R32G32B32_FLOAT,
            0,
            0,
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
            0
        },

        {
            "NORMAL",
            0,
            DXGI_FORMAT_R32G32B32_FLOAT,
            0,
            12,
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
            0
        },

        {
            "TEXCOORD",
            0,
            DXGI_FORMAT_R32G32_FLOAT,
            0,
            24,
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
            0
        }
    };
};

struct VTX_PosNormTexTanBit : VTX_Base
{
    virtual VertexTypes GetVertexType() override
    {
        return EN_VT_POSNRMTEXTANBIT;
    }

    D3D12_INPUT_ELEMENT_DESC InputElementDescs[13] =
    {
        {
            "POSITION", 0,
            DXGI_FORMAT_R32G32B32_FLOAT,
            0, 0,
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0
        },
        {
            "NORMAL", 0,
            DXGI_FORMAT_R32G32B32_FLOAT,
            0, 12,
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0
        },
        {
            "TEXCOORD", 0,
            DXGI_FORMAT_R32G32_FLOAT,
            0, 24,
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0
        },
        {
            "TANGENT", 0,
            DXGI_FORMAT_R32G32B32_FLOAT,
            0, 32,
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0
        },
        {
            "BITANGENT", 0,
            DXGI_FORMAT_R32G32B32_FLOAT,
            0, 44,
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0
        },
        {
            "INSTANCE_WORLD", 0,
            DXGI_FORMAT_R32G32B32A32_FLOAT,
            1, 0,
            D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA, 1
        },
        {
            "INSTANCE_WORLD", 1,
            DXGI_FORMAT_R32G32B32A32_FLOAT,
            1, 16,
            D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA, 1
        },
        {
            "INSTANCE_WORLD", 2,
            DXGI_FORMAT_R32G32B32A32_FLOAT,
            1, 32,
            D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA, 1
        },
        {
            "INSTANCE_WORLD", 3,
            DXGI_FORMAT_R32G32B32A32_FLOAT,
            1, 48,
            D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA, 1
        },
        {
            "INSTANCE_INV", 0,
            DXGI_FORMAT_R32G32B32A32_FLOAT,
            1, 64,
            D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA, 1
        },
        {
            "INSTANCE_INV", 1,
            DXGI_FORMAT_R32G32B32A32_FLOAT,
            1, 80,
            D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA, 1
        },
        {
            "INSTANCE_INV", 2,
            DXGI_FORMAT_R32G32B32A32_FLOAT,
            1, 96,
            D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA, 1
        },
        {
            "INSTANCE_INV", 3,
            DXGI_FORMAT_R32G32B32A32_FLOAT,
            1, 112,
            D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA, 1
        }
    };
};