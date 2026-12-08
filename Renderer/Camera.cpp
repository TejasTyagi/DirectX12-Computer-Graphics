#include "Camera.h"

Camera*
Camera::s_current =
nullptr;

Camera::Camera()
{
    m_projection =
    {};

    m_view =
    {};

    m_position =
    {};

    m_lookAt =
    {};

    m_rotation =
    {};

    m_angle =
        0.0f;
}

Camera::Camera(
    int _width,
    int _height
)
{
    m_position =
    {};

    m_lookAt =
    {};

    m_rotation =
    {};

    m_angle =
        0.0f;

    XMMATRIX projection =
        XMMatrixPerspectiveFovLH(
            DirectX
            ::XMConvertToRadians(
                45.0f
            ),
            static_cast<float>(
                _width
                )
            /
            static_cast<float>(
                _height
                ),
            0.1f,
            100.0f
        );

    XMStoreFloat4x4(
        &m_projection,
        projection
    );

    m_position =
    {
        0.0f,
        0.0f,
        -10.0f
    };

    m_lookAt =
    {
        0.0f,
        0.0f,
        0.0f
    };

    XMVECTOR camUp =
    {
        0.0f,
        1.0f,
        0.0f
    };

    XMMATRIX view =
        XMMatrixLookAtLH(
            XMLoadFloat3(
                &m_position
            ),
            XMLoadFloat3(
                &m_lookAt
            ),
            camUp
        );

    XMStoreFloat4x4(
        &m_view,
        view
    );
}

Camera::~Camera()
{}

void Camera::Rotate()
{
    m_angle +=
        0.1f;

    m_lookAt.x =
        cos(
            DirectX
            ::XMConvertToRadians(
                m_angle
            )
        )
        *
        100.0f;

    m_lookAt.z =
        sin(
            DirectX
            ::XMConvertToRadians(
                m_angle
            )
        )
        *
        100.0f;

    XMVECTOR camUp =
    {
        0.0f,
        1.0f,
        0.0f
    };

    XMMATRIX view =
        XMMatrixLookAtLH(
            XMLoadFloat3(
                &m_position
            ),
            XMLoadFloat3(
                &m_lookAt
            ),
            camUp
        );

    XMStoreFloat4x4(
        &m_view,
        view
    );
}