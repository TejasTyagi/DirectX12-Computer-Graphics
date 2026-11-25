#pragma once

#include "StandardIncludes.h"

class Camera
{
public:
    Camera();
    Camera(int _width, int _height);
    virtual ~Camera();

    static Camera* Current()
    {
        return s_current;
    }

    static void SetCurrent(Camera* _camera)
    {
        s_current = _camera;
    }

    XMMATRIX GetViewProjection() const
    {
        return XMLoadFloat4x4(&m_view) * XMLoadFloat4x4(&m_projection);
    }

    XMMATRIX GetView() const
    {
        return XMLoadFloat4x4(&m_view);
    }

    XMMATRIX GetProjection() const
    {
        return XMLoadFloat4x4(&m_projection);
    }

    XMVECTOR GetPosition() const
    {
        return XMLoadFloat3(&m_position);
    }

    void ConfigureOrthographic(float _width, float _height)
    {
        m_position = XMFLOAT3(0.0f, 0.0f, -10.0f);
        m_lookAt = XMFLOAT3(0.0f, 0.0f, 0.0f);
        m_rotation = XMFLOAT3(0.0f, 0.0f, 0.0f);
        m_angle = 0.0f;

        XMStoreFloat4x4(&m_view, XMMatrixLookAtLH(
            XMLoadFloat3(&m_position),
            XMLoadFloat3(&m_lookAt),
            XMVectorSet(0, 1, 0, 0)
        ));

        XMStoreFloat4x4(&m_projection, XMMatrixOrthographicLH(
            _width, _height, 0.1f, 100.0f
        ));
    }

    void Rotate();

private:
    static Camera* s_current;
    XMFLOAT4X4 m_projection;
    XMFLOAT4X4 m_view;
    XMFLOAT3 m_position;
    XMFLOAT3 m_lookAt;
    XMFLOAT3 m_rotation;
    float m_angle;
};
