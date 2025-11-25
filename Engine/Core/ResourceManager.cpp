#include "ResourceManager.h"
#include <iostream>

namespace Engine {
    ResourceManager& ResourceManager::GetInstance() {
        static ResourceManager instance;
        return instance;
    }

    std::shared_ptr<Model> ResourceManager::LoadModel(ID3D11Device* device, const std::string& filepath) {
        // Check if already loaded
        auto it = m_models.find(filepath);
        if (it != m_models.end()) {
            if (auto model = it->second.lock()) {
                return model;
            }
        }

        // Load new model
        auto model = std::make_shared<Model>();
        if (model->LoadFromFile(device, filepath)) {
            m_models[filepath] = model;
            return model;
        }

        return nullptr;
    }

    std::shared_ptr<Texture> ResourceManager::LoadTexture(ID3D11Device* device, const std::string& filepath) {
        // Check if already loaded
        auto it = m_textures.find(filepath);
        if (it != m_textures.end()) {
            if (auto texture = it->second.lock()) {
                return texture;
            }
        }

        // Load new texture
        auto texture = std::make_shared<Texture>();
        if (texture->LoadFromFile(device, filepath)) {
            m_textures[filepath] = texture;
            return texture;
        }

        return nullptr;
    }

    void ResourceManager::UnloadModel(const std::string& filepath) {
        m_models.erase(filepath);
    }

    void ResourceManager::UnloadTexture(const std::string& filepath) {
        m_textures.erase(filepath);
    }

    void ResourceManager::Clear() {
        m_models.clear();
        m_textures.clear();
    }
}

