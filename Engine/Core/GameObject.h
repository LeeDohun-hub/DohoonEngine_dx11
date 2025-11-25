#pragma once

#include "../Graphics/Model.h"
#include <DirectXMath.h>
#include <memory>
#include <string>

using namespace DirectX;

namespace Engine {
    class GameObject {
    public:
        GameObject();
        GameObject(const std::string& name);
        ~GameObject();

        void SetModel(std::shared_ptr<Model> model);
        std::shared_ptr<Model> GetModel() const { return m_model; }

        void SetPosition(float x, float y, float z);
        void SetPosition(const XMFLOAT3& position);
        XMFLOAT3 GetPosition() const { return m_position; }

        void SetRotation(float x, float y, float z);
        void SetRotation(const XMFLOAT3& rotation);
        XMFLOAT3 GetRotation() const { return m_rotation; }

        void SetScale(float x, float y, float z);
        void SetScale(const XMFLOAT3& scale);
        void SetScale(float uniformScale);
        XMFLOAT3 GetScale() const { return m_scale; }

        XMMATRIX GetWorldMatrix() const;

        const std::string& GetName() const { return m_name; }
        void SetName(const std::string& name) { m_name = name; }

        void Render(ID3D11DeviceContext* context);

    private:
        std::string m_name;
        std::shared_ptr<Model> m_model;
        XMFLOAT3 m_position;
        XMFLOAT3 m_rotation;
        XMFLOAT3 m_scale;
    };
}

