#pragma once

#include "Mesh.h"
#include "Texture.h"
#include <d3d11.h>
#include <string>
#include <vector>
#include <memory>

namespace Engine {
    class Model {
    public:
        Model();
        ~Model();

        bool LoadFromFile(ID3D11Device* device, const std::string& filepath);
        void Render(ID3D11DeviceContext* context);
        void Shutdown();

        void SetTexture(std::shared_ptr<Texture> texture);
        std::shared_ptr<Texture> GetTexture() const { return m_texture; }

        void AddMesh(std::unique_ptr<Mesh> mesh);
        const std::vector<std::unique_ptr<Mesh>>& GetMeshes() const { return m_meshes; }

    private:
        std::vector<std::unique_ptr<Mesh>> m_meshes;
        std::shared_ptr<Texture> m_texture;
    };
}

