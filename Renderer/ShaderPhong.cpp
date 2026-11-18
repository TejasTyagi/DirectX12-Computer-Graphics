#include "ShaderPhong.h"
#include "Renderer.h"

ShaderPhong::ShaderPhong()
{
    SetShaderFile(
        L"Phong.hlsl"
    );
}

void ShaderPhong::CreatePipelineState()
{
    VTX_PosNormTex* vtx =
        new VTX_PosNormTex();

    SetVertexType(
        vtx
    );

    SetInputElementDescs(
        vtx->InputElementDescs
    );

    SetInputElemDescSize(
        _countof(
            vtx->InputElementDescs
        )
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
        EN_PSD_CULL_FRONT
    );

    auto cbData =
        reinterpret_cast<CB_Phong*>(
            ConstantBufferAddress()
            );

    FXMVECTOR lightPos =
        FXMVECTOR
    {
        0.0f,
        0.5f,
        -1.0f,
        0.0f
    };

    XMStoreFloat4(
        &cbData
        ->material
        .DiffuseColor,
        FXMVECTOR
        {
            1.0f,
            1.0f,
            1.0f,
            1.0f
        }
    );

    XMStoreFloat(
        &cbData
        ->material
        .SpecularStrength,
        FXMVECTOR
        {
            4.0f
        }
    );

    XMStoreFloat4(
        &cbData
        ->material
        .SpecularColor,
        FXMVECTOR
        {
            1.0f,
            0.0f,
            0.0f,
            1.0f
        }
    );

    cbData
        ->material
        .TexIndDiffuse =
        _renderable
        ->GetTexDiffuse()
        ->GetIndex();

    if (
        _renderable
        ->GetTexSpecular()
        ==
        nullptr
        )
    {
        cbData
            ->material
            .TexIndSpecular =
            -1;
    }
    else
    {
        cbData
            ->material
            .TexIndSpecular =
            _renderable
            ->GetTexSpecular()
            ->GetIndex();
    }

    for (
        UINT count = 0;
        count < 1;
        count++
        )
    {
        FXMVECTOR origin =
            FXMVECTOR
        {
            -0.8f
            +
            (
                0.5f
                *
                count
            ),
            0.0f,
            0.0f,
            0.0f
        };

        XMStoreFloat4(
            &cbData
            ->lights[count]
            .AmbientColor,
            FXMVECTOR
            {
                0.1f,
                0.1f,
                0.1f,
                1.0f
            }
        );

        XMStoreFloat3(
            &cbData
            ->lights[count]
            .Position,
            lightPos
        );

        XMStoreFloat4(
            &cbData
            ->lights[count]
            .Color,
            FXMVECTOR
            {
                1.0f,
                1.0f,
                1.0f,
                1.0f
            }
        );

        XMStoreFloat3(
            &cbData
            ->lights[count]
            .ConstLinQuad,
            FXMVECTOR
            {
                1.0f,
                0.02f,
                0.005f,
                0.0f
            }
        );

        XMStoreFloat3(
            &cbData
            ->lights[count]
            .SpotDirection,
            XMVectorSubtract(
                origin,
                lightPos
            )
        );

        XMStoreFloat2(
            &cbData
            ->lights[count]
            .SpotConeFalloff,
            FXMVECTOR
            {
                XMConvertToRadians(
                    10.0f
                ),
                100.0f,
                0.0f,
                0.0f
            }
        );
    }

    cbData
        ->LightCount =
        1;

    XMStoreFloat4(
        &cbData
        ->CameraPosition,
        FXMVECTOR
        {
            0.0f,
            1.0f,
            -3.0f,
            0.0f
        }
    );
}