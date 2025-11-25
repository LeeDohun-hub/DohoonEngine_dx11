#include "Scene.h"

namespace Engine {
    Scene::Scene() {
    }

    Scene::~Scene() {
        Clear();
    }

    void Scene::AddGameObject(std::shared_ptr<GameObject> gameObject) {
        if (gameObject) {
            m_gameObjects.push_back(gameObject);
        }
    }

    void Scene::RemoveGameObject(std::shared_ptr<GameObject> gameObject) {
        m_gameObjects.erase(
            std::remove(m_gameObjects.begin(), m_gameObjects.end(), gameObject),
            m_gameObjects.end()
        );
    }

    void Scene::Clear() {
        m_gameObjects.clear();
    }

    void Scene::SetCamera(std::shared_ptr<Camera> camera) {
        m_camera = camera;
    }
}

