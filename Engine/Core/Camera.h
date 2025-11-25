#pragma once

#include <DirectXMath.h>
#include <memory>

using namespace DirectX;

namespace Engine {
    class Camera {
    public:
        Camera();
        ~Camera();

        void SetPosition(float x, float y, float z);
        void SetPosition(const XMFLOAT3& position);
        void SetRotation(float pitch, float yaw, float roll);
        void SetRotation(const XMFLOAT3& rotation);

        XMFLOAT3 GetPosition() const { return m_position; }
        XMFLOAT3 GetRotation() const { return m_rotation; }

        void MoveForward(float distance);
        void MoveRight(float distance);
        void MoveUp(float distance);
        void Rotate(float pitch, float yaw, float roll);

        XMMATRIX GetViewMatrix() const;
        XMMATRIX GetProjectionMatrix() const;

        void SetProjection(float fov, float aspectRatio, float nearPlane, float farPlane);
        void SetProjectionOrthographic(float width, float height, float nearPlane, float farPlane);

        void Update();

    private:
        void CalculateViewMatrix();

        XMFLOAT3 m_position;
        XMFLOAT3 m_rotation;
        XMMATRIX m_viewMatrix;
        XMMATRIX m_projectionMatrix;

        float m_fov;
        float m_aspectRatio;
        float m_nearPlane;
        float m_farPlane;
        bool m_projectionDirty;
    };
}

