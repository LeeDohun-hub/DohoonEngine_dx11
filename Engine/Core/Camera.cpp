#include "Camera.h"
#include <cmath>

namespace Engine {
    Camera::Camera()
        : m_position(0.0f, 0.0f, -5.0f)
        , m_rotation(0.0f, 0.0f, 0.0f)
        , m_fov(XM_PI / 4.0f)
        , m_aspectRatio(16.0f / 9.0f)
        , m_nearPlane(0.1f)
        , m_farPlane(100.0f)
        , m_projectionDirty(true)
    {
        m_viewMatrix = XMMatrixIdentity();
        m_projectionMatrix = XMMatrixIdentity();
        CalculateViewMatrix();
    }

    Camera::~Camera() {
    }

    void Camera::SetPosition(float x, float y, float z) {
        m_position = XMFLOAT3(x, y, z);
        CalculateViewMatrix();
    }

    void Camera::SetPosition(const XMFLOAT3& position) {
        m_position = position;
        CalculateViewMatrix();
    }

    void Camera::SetRotation(float pitch, float yaw, float roll) {
        m_rotation = XMFLOAT3(pitch, yaw, roll);
        CalculateViewMatrix();
    }

    void Camera::SetRotation(const XMFLOAT3& rotation) {
        m_rotation = rotation;
        CalculateViewMatrix();
    }

    void Camera::MoveForward(float distance) {
        XMVECTOR forward = XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);
        XMMATRIX rotationMatrix = XMMatrixRotationRollPitchYaw(m_rotation.x, m_rotation.y, m_rotation.z);
        forward = XMVector3TransformNormal(forward, rotationMatrix);
        forward = XMVectorScale(forward, distance);

        XMVECTOR position = XMLoadFloat3(&m_position);
        position = XMVectorAdd(position, forward);
        XMStoreFloat3(&m_position, position);

        CalculateViewMatrix();
    }

    void Camera::MoveRight(float distance) {
        XMVECTOR right = XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f);
        XMMATRIX rotationMatrix = XMMatrixRotationRollPitchYaw(m_rotation.x, m_rotation.y, m_rotation.z);
        right = XMVector3TransformNormal(right, rotationMatrix);
        right = XMVectorScale(right, distance);

        XMVECTOR position = XMLoadFloat3(&m_position);
        position = XMVectorAdd(position, right);
        XMStoreFloat3(&m_position, position);

        CalculateViewMatrix();
    }

    void Camera::MoveUp(float distance) {
        m_position.y += distance;
        CalculateViewMatrix();
    }

    void Camera::Rotate(float pitch, float yaw, float roll) {
        m_rotation.x += pitch;
        m_rotation.y += yaw;
        m_rotation.z += roll;

        // Clamp pitch
        if (m_rotation.x > XM_PI / 2.0f - 0.1f) m_rotation.x = XM_PI / 2.0f - 0.1f;
        if (m_rotation.x < -XM_PI / 2.0f + 0.1f) m_rotation.x = -XM_PI / 2.0f + 0.1f;

        CalculateViewMatrix();
    }

    XMMATRIX Camera::GetViewMatrix() const {
        return m_viewMatrix;
    }

    XMMATRIX Camera::GetProjectionMatrix() const {
        return m_projectionMatrix;
    }

    void Camera::SetProjection(float fov, float aspectRatio, float nearPlane, float farPlane) {
        m_fov = fov;
        m_aspectRatio = aspectRatio;
        m_nearPlane = nearPlane;
        m_farPlane = farPlane;
        m_projectionDirty = true;
    }

    void Camera::SetProjectionOrthographic(float width, float height, float nearPlane, float farPlane) {
        m_aspectRatio = width / height;
        m_nearPlane = nearPlane;
        m_farPlane = farPlane;
        m_projectionDirty = true;
        // Note: This sets up for orthographic, but Update() uses perspective
        // You may want to add an orthographic flag and handle it in Update()
    }

    void Camera::Update() {
        if (m_projectionDirty) {
            m_projectionMatrix = XMMatrixPerspectiveFovLH(m_fov, m_aspectRatio, m_nearPlane, m_farPlane);
            m_projectionDirty = false;
        }
    }

    void Camera::CalculateViewMatrix() {
        XMVECTOR position = XMLoadFloat3(&m_position);
        XMVECTOR up = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
        XMVECTOR forward = XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);

        XMMATRIX rotationMatrix = XMMatrixRotationRollPitchYaw(m_rotation.x, m_rotation.y, m_rotation.z);
        forward = XMVector3TransformNormal(forward, rotationMatrix);
        up = XMVector3TransformNormal(up, rotationMatrix);

        XMVECTOR lookAt = XMVectorAdd(position, forward);
        m_viewMatrix = XMMatrixLookAtLH(position, lookAt, up);
    }
}

