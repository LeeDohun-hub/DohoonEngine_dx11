#pragma once

#include "GameObject.h"
#include "Camera.h"
#include <vector>
#include <memory>

namespace Engine {
    class Scene {
    public:
        Scene();
        ~Scene();

        void AddGameObject(std::shared_ptr<GameObject> gameObject);
        void RemoveGameObject(std::shared_ptr<GameObject> gameObject);
        void Clear();

        void SetCamera(std::shared_ptr<Camera> camera);
        std::shared_ptr<Camera> GetCamera() const { return m_camera; }

        const std::vector<std::shared_ptr<GameObject>>& GetGameObjects() const { return m_gameObjects; }

    private:
        std::vector<std::shared_ptr<GameObject>> m_gameObjects;
        std::shared_ptr<Camera> m_camera;
    };
}

