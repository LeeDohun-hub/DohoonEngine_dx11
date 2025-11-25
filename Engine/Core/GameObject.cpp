#include "GameObject.h"
#include "../Graphics/Model.h"

namespace Engine {
    GameObject::GameObject()
        : m_name("GameObject")
        , m_position(0.0f, 0.0f, 0.0f)
        , m_rotation(0.0f, 0.0f, 0.0f)
        , m_scale(1.0f, 1.0f, 1.0f)
    {
    }

    GameObject::GameObject(const std::string& name)
        : m_name(name)
        , m_position(0.0f, 0.0f, 0.0f)
        , m_rotation(0.0f, 0.0f, 0.0f)
        , m_scale(1.0f, 1.0f, 1.0f)
    {
    }

    GameObject::~GameObject() {
    }

    void GameObject::SetModel(std::shared_ptr<Model> model) {
        m_model = model;
    }

    void GameObject::SetPosition(float x, float y, float z) {
        m_position = XMFLOAT3(x, y, z);
    }

    void GameObject::SetPosition(const XMFLOAT3& position) {
        m_position = position;
    }

    void GameObject::SetRotation(float x, float y, float z) {
        m_rotation = XMFLOAT3(x, y, z);
    }

    void GameObject::SetRotation(const XMFLOAT3& rotation) {
        m_rotation = rotation;
    }

    void GameObject::SetScale(float x, float y, float z) {
        m_scale = XMFLOAT3(x, y, z);
    }

    void GameObject::SetScale(const XMFLOAT3& scale) {
        m_scale = scale;
    }

    void GameObject::SetScale(float uniformScale) {
        m_scale = XMFLOAT3(uniformScale, uniformScale, uniformScale);
    }

    XMMATRIX GameObject::GetWorldMatrix() const {
        XMMATRIX translation = XMMatrixTranslation(m_position.x, m_position.y, m_position.z);
        XMMATRIX rotation = XMMatrixRotationRollPitchYaw(m_rotation.x, m_rotation.y, m_rotation.z);
        XMMATRIX scale = XMMatrixScaling(m_scale.x, m_scale.y, m_scale.z);

        return scale * rotation * translation;
    }

    void GameObject::Render(ID3D11DeviceContext* context) {
        if (m_model) {
            m_model->Render(context);
        }
    }
}

