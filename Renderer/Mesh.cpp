#include "Mesh.h"
#include "Renderer.h"
#include "Skybox.h"
#include "ShaderPhong.h"
#include "ShaderSkybox.h"
#include "VertexStructs.h"
#include "OBJLoader.h"

Mesh::Mesh()
{
    m_vertexBuffer =
        nullptr;

    m_vertexBufferView =
    {};

    m_indexBufferSize =
        0;

    m_indexBuffer =
        nullptr;

    m_indexBufferView =
    {};
}

Mesh::~Mesh()
{
    Texture* t =
        GetTexDiffuse();

    if (
        t
        !=
        nullptr
        )
    {
        delete t;

        SetTexDiffuse(
            nullptr
        );
    }

    t =
        GetTexSpecular();

    if (
        t
        !=
        nullptr
        )
    {
        delete t;

        SetTexSpecular(
            nullptr
        );
    }
}

void Mesh::Initialize(
    string _filename,
    Shader* _shader
)
{
    SetShader(
        _shader
    );

    CreateVertexBuffer(
        _filename
    );
}

void Mesh::CreateVertexBuffer(
    string _fileName
)
{
    OBJLoader objLoader;

    objLoader.ReadFile(
        _fileName
    );

    objLoader.ProcessOBJ();

    if (
        objLoader.GetMapDiffuse()
        !=
        ""
        )
    {
        Texture* t0;

        if (
            dynamic_cast<
            ShaderSkybox*
            >(
                GetShader()
                )
            !=
            nullptr
            )
        {
            t0 =
                new Skybox();
        }
        else
        {
            t0 =
                new Texture();
        }

        t0->Initialize(
            "Assets\\Textures\\"
            +
            objLoader.GetMapDiffuse(),
            GetShader()
        );

        SetTexDiffuse(
            t0
        );
    }

    if (
        objLoader.GetMapSpecular()
        !=
        ""
        )
    {
        Texture* t1 =
            new Texture();

        t1->Initialize(
            "Assets\\Textures\\"
            +
            objLoader.GetMapSpecular(),
            GetShader()
        );

        SetTexSpecular(
            t1
        );
    }

    VTX_Base* vtxb =
        GetShader()
        ->GetVertexType();

    UINT vertexBufferSize =
        0;

    UINT vertexBufferStride =
        0;

    vector<float> meshData =
    {};

    switch (
        vtxb
        ->GetVertexType()
        )
    {
    case EN_VT_POSNRMTEX:

        for (
            auto& v :
            objLoader.GetVertices()
            )
        {
            meshData.push_back(
                v.pos.x
            );

            meshData.push_back(
                v.pos.y
            );

            meshData.push_back(
                v.pos.z
            );

            meshData.push_back(
                v.nrm.nx
            );

            meshData.push_back(
                v.nrm.ny
            );

            meshData.push_back(
                v.nrm.nz
            );

            meshData.push_back(
                v.tex.u
            );

            meshData.push_back(
                v.tex.v
            );
        }

        vertexBufferStride =
            8
            *
            sizeof(float);

        break;

    case EN_VT_POS:

        for (
            auto& v :
            objLoader.GetVertices()
            )
        {
            meshData.push_back(
                v.pos.x
            );

            meshData.push_back(
                v.pos.y
            );

            meshData.push_back(
                v.pos.z
            );
        }

        vertexBufferStride =
            3
            *
            sizeof(float);

        break;
    }

    vertexBufferSize =
        static_cast<UINT>(
            meshData.size()
            *
            sizeof(float)
            );

    auto heapProperties =
        CD3DX12_HEAP_PROPERTIES(
            D3D12_HEAP_TYPE_UPLOAD
        );

    auto resourceDescr =
        CD3DX12_RESOURCE_DESC::Buffer(
            vertexBufferSize
        );

    auto device =
        Renderer
        ::GetInstance()
        .GetDevice()
        .Get();

    M_ASSERT(
        SUCCEEDED(
            device
            ->CreateCommittedResource(
                &heapProperties,
                D3D12_HEAP_FLAG_NONE,
                &resourceDescr,
                D3D12_RESOURCE_STATE_GENERIC_READ,
                nullptr,
                IID_PPV_ARGS(
                    &m_vertexBuffer
                )
            )
        ),
        "Failed to create commit resource."
    );

    UINT8*
        pVertexDataBegin;

    CD3DX12_RANGE
        readRange(
            0,
            0
        );

    M_ASSERT(
        SUCCEEDED(
            m_vertexBuffer
            ->Map(
                0,
                &readRange,
                reinterpret_cast<void**>(
                    &pVertexDataBegin
                    )
            )
        ),
        "Failed to map vertex buffer"
    );

    memcpy(
        pVertexDataBegin,
        meshData.data(),
        vertexBufferSize
    );

    m_vertexBuffer
        ->Unmap(
            0,
            nullptr
        );

    m_vertexBufferView
        .BufferLocation =
        m_vertexBuffer
        ->GetGPUVirtualAddress();

    m_vertexBufferView
        .StrideInBytes =
        vertexBufferStride;

    m_vertexBufferView
        .SizeInBytes =
        vertexBufferSize;
}

void Mesh::Render(
    XMMATRIX _viewProj
)
{
    auto r =
        &Renderer
        ::GetInstance();

    auto c =
        r
        ->GetCommands()
        ->GetCommandList()
        .Get();

    auto cbData =
        reinterpret_cast<
        Shader::ConstantBuffer*
        >(
            GetShader()
            ->ConstantBufferAddress()
            );

    XMStoreFloat4x4(
        &cbData->WVP,
        XMMatrixTranspose(
            _viewProj
        )
    );

    c->IASetPrimitiveTopology(
        D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST
    );

    c->IASetVertexBuffers(
        0,
        1,
        &m_vertexBufferView
    );

    c->IASetIndexBuffer(
        &m_indexBufferView
    );

    c->DrawInstanced(
        m_vertexBufferView.SizeInBytes
        /
        m_vertexBufferView.StrideInBytes,
        1,
        0,
        0
    );
}