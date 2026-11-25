#include "ShaderPhong.h"
#include "Renderer.h"
#include "Texture.h"
#include "Camera.h"

ShaderPhong::ShaderPhong()
{
    SetShaderFile(L"Phong.hlsl");
}

void ShaderPhong::CreatePipelineState()
{
    VTX_PosNormTexTanBit* vtx =
        new VTX_PosNormTexTanBit();

    SetVertexType(vtx);

    SetInputElementDescs(
        vtx->InputElementDescs
    );

    SetInputElemDescSize(
        _countof(vtx->InputElementDescs)
    );

    SetConstantBufferSize(
        sizeof(CB_Phong)
    );

    Shader::CreatePipelineState();
}

void ShaderPhong::CreateConstantBuffer(
    UINT64 _bufferSize
)
{
    Shader::CreateConstantBuffer(
        sizeof(CB_Phong)
    );
}

void ShaderPhong::SetPipelineState(
    IRenderable* _renderable,
    PipelineStateDefs _def
)
{
    Shader::SetPipelineState(
        _renderable,
        _def
    );

    auto cbData =
        reinterpret_cast<CB_Phong*>(
            ConstantBufferAddress()
            );

    XMVECTOR lightPos =
        XMVectorSet(
            0.0f,
            0.5f,
            -2.5f,
            0.0f
        );

    cbData->material.DiffuseColor =
        XMFLOAT4(
            1.0f,
            1.0f,
            1.0f,
            1.0f
        );

    cbData->material.SpecularStrength =
        4.0f;

    cbData->material.SpecularColor =
        XMFLOAT4(
            1.0f,
            1.0f,
            1.0f,
            1.0f
        );

    if (_renderable->GetTexDiffuse() == nullptr)
    {
        cbData->material.TexIndDiffuse = -1;
    }
    else
    {
        cbData->material.TexIndDiffuse =
            _renderable->GetTexDiffuse()->GetIndex();
    }

    if (_renderable->GetTexSpecular() == nullptr)
    {
        cbData->material.TexIndSpecular = -1;
    }
    else
    {
        cbData->material.TexIndSpecular =
            _renderable->GetTexSpecular()->GetIndex();
    }

    if (_renderable->GetTexNormal() == nullptr)
    {
        cbData->material.TexIndNormal = -1;
    }
    else
    {
        cbData->material.TexIndNormal =
            _renderable->GetTexNormal()->GetIndex();
    }

    for (UINT count = 0; count < 1; count++)
    {
        XMVECTOR origin =
            XMVectorSet(
                -0.8f + (0.5f * count),
                0.0f,
                0.0f,
                0.0f
            );

        cbData->lights[count].AmbientColor =
            XMFLOAT4(
                0.2f,
                0.2f,
                0.2f,
                1.0f
            );

        XMStoreFloat3(
            &cbData->lights[count].Position,
            lightPos
        );

        cbData->lights[count].Color =
            XMFLOAT4(
                1.0f,
                1.0f,
                1.0f,
                1.0f
            );

        cbData->lights[count].ConstLinQuad =
            XMFLOAT3(
                1.0f,
                0.02f,
                0.005f
            );

        XMStoreFloat3(
            &cbData->lights[count].SpotDirection,
            XMVectorSubtract(
                origin,
                lightPos
            )
        );

        cbData->lights[count].SpotConeFalloff =
            XMFLOAT2(
                XMConvertToRadians(10.0f),
                100.0f
            );
    }

    cbData->LightCount = 1;

    cbData->InstancingEnabled =
        _renderable->IsInstanced() ? 1 : 0;

    XMStoreFloat4(
        &cbData->CameraPosition,
        Camera::Current()->GetPosition()
    );
}