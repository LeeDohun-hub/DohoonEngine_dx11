#pragma once

#include "../Graphics/Model.h"
#include "../Graphics/Texture.h"
#include <string>
#include <unordered_map>
#include <memory>

namespace Engine {
    class ResourceManager {
    public:
        static ResourceManager& GetInstance();

        std::shared_ptr<Model> LoadModel(ID3D11Device* device, const std::string& filepath);
        std::shared_ptr<Texture> LoadTexture(ID3D11Device* device, const std::string& filepath);

        void UnloadModel(const std::string& filepath);
        void UnloadTexture(const std::string& filepath);

        void Clear();

    private:
        ResourceManager() = default;
        ~ResourceManager() = default;
        ResourceManager(const ResourceManager&) = delete;
        ResourceManager& operator=(const ResourceManager&) = delete;

        std::unordered_map<std::string, std::weak_ptr<Model>> m_models;
        std::unordered_map<std::string, std::weak_ptr<Texture>> m_textures;
    };
}

