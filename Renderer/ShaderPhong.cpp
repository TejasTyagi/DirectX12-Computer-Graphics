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

void ShaderPhong::SetPipelineState()
{
    Shader::SetPipelineState();

    auto cbData =
        reinterpret_cast<CB_Phong*>(
            ConstantBufferAddress()
            );

    XMStoreFloat4(
        &cbData->material.DiffuseColor,
        FXMVECTOR
        {
            1.0f,
            1.0f,
            1.0f,
            1.0f
        }
    );

    XMStoreFloat(
        &cbData->material.SpecularStrength,
        FXMVECTOR
        {
            4.0f
        }
    );

    XMStoreFloat4(
        &cbData->material.SpecularColor,
        FXMVECTOR
        {
            2.0f,
            0.0f,
            0.0f,
            1.0f
        }
    );

    FXMVECTOR lightPos =
        FXMVECTOR
    {
        0.0f,
        0.5f,
        -1.0f,
        0.0f
    };

    for (
        UINT count = 0;
        count < 5;
        count++
        )
    {
        float x =
            -0.8f
            +
            0.4f
            *
            count;

        FXMVECTOR origin =
        {
            x,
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
                0.05f,
                0.05f,
                0.05f,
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
                count
                *
                0.25f,

                1.0f,

                0.0f,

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
                0.09f,
                0.32f,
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

    cbData->LightCount =
        5;

    XMStoreFloat4(
        &cbData->CameraPosition,
        FXMVECTOR
        {
            0.0f,
            1.0f,
            -3.0f,
            0.0f
        }
    );
}