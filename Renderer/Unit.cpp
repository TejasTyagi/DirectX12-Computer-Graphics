#include "Unit.h"
#include "Renderer.h"

Unit::Unit()
{
    m_position = { 0, 0, 0 };
    m_rotation = { 0, 0, 0 };
    m_scale = { 1, 1, 1 };
}

Unit::~Unit()
{}

void Unit::Render(
    XMMATRIX _viewProj
)
{
    auto cbData =
        reinterpret_cast<
        Shader::ConstantBuffer*
        >(
            GetShader()
            ->ConstantBufferAddress()
            );

    XMMATRIX world =
        XMMatrixScaling(
            m_scale.x,
            m_scale.y,
            m_scale.z
        );

    world *=
        XMMatrixRotationRollPitchYaw(
            m_rotation.x, m_rotation.y, m_rotation.z
        );

    world *=
        XMMatrixTranslation(
            m_position.x,
            m_position.y,
            m_position.z
        );

    XMStoreFloat4x4(
        &cbData->World,
        XMMatrixTranspose(
            world
        )
    );

    XMVECTOR determinant;

    XMMATRIX inverseMatrix =
        XMMatrixInverse(
            &determinant,
            world
        );

    XMMATRIX inverseTransposeWorld =
        XMMatrixTranspose(
            inverseMatrix
        );

    XMStoreFloat4x4(
        &cbData->InvWorld,
        XMMatrixTranspose(
            inverseTransposeWorld
        )
    );

    Mesh::Render(
        world
        *
        _viewProj
    );
}