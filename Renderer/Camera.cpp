#include "Camera.h"

Camera::Camera()
{
    m_projection = {};
    m_view = {};
}

Camera::Camera(int _width, int _height)
{
    XMMATRIX projection = XMMatrixPerspectiveFovLH(
        DirectX::XMConvertToRadians(45.0f),
        (float)_width / (float)_height,
        0.1f,
        100.0f
    );

    XMStoreFloat4x4(
        &m_projection,
        projection
    );

    XMVECTOR camPos = { 0.0f, 0.0f, -1.0f };
    XMVECTOR lookAt = { 0.0f, 0.0f, 0.0f };
    XMVECTOR camUp = { 0.0f, 1.0f, 0.0f };

    XMMATRIX view =
        XMMatrixLookAtLH(
            camPos,
            lookAt,
            camUp
        );

    XMStoreFloat4x4(
        &m_view,
        view
    );
}

Camera::~Camera()
{}