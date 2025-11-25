#include "Model.h"
#include "Texture.h"
#include <iostream>
#include <filesystem>

#ifdef ASSIMP_ENABLED
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#else
// Stub definitions when Assimp is not available
namespace Assimp {
    class Importer {
    public:
        const char* GetErrorString() const { return "Assimp not available"; }
        const struct aiScene* ReadFile(const char*, unsigned int) { return nullptr; }
    };
}
struct aiScene {
    unsigned int mNumMeshes = 0;
    unsigned int mNumMaterials = 0;
    unsigned int mFlags = 0;
    void* mRootNode = nullptr;
    void** mMeshes = nullptr;
    void** mMaterials = nullptr;
    bool HasTextures() const { return false; }
};
struct aiMesh {
    unsigned int mNumVertices = 0;
    unsigned int mNumFaces = 0;
    void* mVertices = nullptr;
    void* mNormals = nullptr;
    void* mTextureCoords[8] = { nullptr };
};
struct aiFace {
    unsigned int mNumIndices = 0;
    unsigned int* mIndices = nullptr;
};
struct aiMaterial {
    unsigned int GetTextureCount(int) const { return 0; }
    int GetTexture(int, int, void*) const { return -1; }
};
struct aiString {
    const char* C_Str() const { return ""; }
};
#define aiProcess_Triangulate 0
#define aiProcess_GenNormals 0
#define aiProcess_FlipUVs 0
#define aiProcess_CalcTangentSpace 0
#define AI_SCENE_FLAGS_INCOMPLETE 0
#define aiTextureType_DIFFUSE 0
#define AI_SUCCESS 0
#endif

namespace Engine {
    Model::Model() {
    }

    Model::~Model() {
        Shutdown();
    }

    bool Model::LoadFromFile(ID3D11Device* device, const std::string& filepath) {
#ifdef ASSIMP_DISABLED
        std::cerr << "Assimp is not available. Cannot load model: " << filepath << std::endl;
        std::cerr << "Please install Assimp using: vcpkg install assimp:x64-windows" << std::endl;
        return false;
#else
        // Check if file exists
        std::filesystem::path path(filepath);
        if (!std::filesystem::exists(path)) {
            std::cerr << "Model file not found: " << filepath << std::endl;
            std::cerr << "Current working directory: " << std::filesystem::current_path() << std::endl;
            return false;
        }

        std::cout << "Loading model from: " << std::filesystem::absolute(path) << std::endl;
        
        Assimp::Importer importer;

        const aiScene* scene = importer.ReadFile(
            filepath,
            aiProcess_Triangulate |
            aiProcess_GenNormals |
            aiProcess_FlipUVs |
            aiProcess_CalcTangentSpace
        );

        if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
            std::cerr << "Assimp error: " << importer.GetErrorString() << std::endl;
            std::cerr << "Attempted to load: " << std::filesystem::absolute(path) << std::endl;
            return false;
        }

        // Process all meshes
        for (unsigned int i = 0; i < scene->mNumMeshes; ++i) {
#ifdef ASSIMP_ENABLED
            aiMesh* aiMesh = scene->mMeshes[i];
#else
            aiMesh* aiMesh = reinterpret_cast<aiMesh*>(scene->mMeshes[i]);
#endif
            
            std::vector<Vertex> vertices;
            std::vector<unsigned int> indices;

            // Process vertices
            for (unsigned int j = 0; j < aiMesh->mNumVertices; ++j) {
                Vertex vertex;

                // Position
                vertex.position.x = aiMesh->mVertices[j].x;
                vertex.position.y = aiMesh->mVertices[j].y;
                vertex.position.z = aiMesh->mVertices[j].z;

                // Texture coordinates
                if (aiMesh->mTextureCoords[0]) {
                    vertex.texCoord.x = aiMesh->mTextureCoords[0][j].x;
                    vertex.texCoord.y = aiMesh->mTextureCoords[0][j].y;
                } else {
                    vertex.texCoord.x = 0.0f;
                    vertex.texCoord.y = 0.0f;
                }

                // Normals
                if (aiMesh->mNormals) {
                    vertex.normal.x = aiMesh->mNormals[j].x;
                    vertex.normal.y = aiMesh->mNormals[j].y;
                    vertex.normal.z = aiMesh->mNormals[j].z;
                } else {
                    vertex.normal.x = 0.0f;
                    vertex.normal.y = 1.0f;
                    vertex.normal.z = 0.0f;
                }

                vertices.push_back(vertex);
            }

            // Process indices
            for (unsigned int j = 0; j < aiMesh->mNumFaces; ++j) {
                aiFace face = aiMesh->mFaces[j];
                for (unsigned int k = 0; k < face.mNumIndices; ++k) {
                    indices.push_back(face.mIndices[k]);
                }
            }

            // Create mesh
            auto mesh = std::make_unique<Mesh>();
            if (mesh->Initialize(device, vertices, indices)) {
                m_meshes.push_back(std::move(mesh));
            }
        }

        // Load texture and material properties
        bool textureLoaded = false;
        
        if (scene->mNumMaterials > 0) {
            // Process all materials (each mesh can have its own material)
            for (unsigned int i = 0; i < scene->mNumMaterials; ++i) {
#ifdef ASSIMP_ENABLED
                aiMaterial* material = scene->mMaterials[i];
#else
                aiMaterial* material = reinterpret_cast<aiMaterial*>(scene->mMaterials[i]);
#endif
                
                // Try to load diffuse texture
                if (material->GetTextureCount(aiTextureType_DIFFUSE) > 0) {
                    aiString texturePath;
                    if (material->GetTexture(aiTextureType_DIFFUSE, 0, &texturePath) == AI_SUCCESS) {
                        std::filesystem::path modelPath(filepath);
                        std::filesystem::path textureFullPath = modelPath.parent_path() / texturePath.C_Str();
                        
                        std::cout << "Attempting to load texture: " << textureFullPath << std::endl;
                        
                        // Try multiple paths for texture
                        std::vector<std::filesystem::path> texturePaths = {
                            textureFullPath,
                            modelPath.parent_path().parent_path() / texturePath.C_Str(),
                            std::filesystem::path(texturePath.C_Str()),  // Absolute path
                        };
                        
                        for (const auto& texPath : texturePaths) {
                            if (std::filesystem::exists(texPath)) {
                                auto texture = std::make_shared<Texture>();
                                if (texture->LoadFromFile(device, texPath.string())) {
                                    m_texture = texture;
                                    textureLoaded = true;
                                    std::cout << "Successfully loaded texture: " << texPath << std::endl;
                                    break;
                                }
                            }
                        }
                        
                        if (!textureLoaded) {
                            std::cout << "Texture not found, will use default color" << std::endl;
                        }
                    }
                }
            }
        }
        
        // If no texture was loaded, create a default white texture
        if (!textureLoaded) {
            std::cout << "No texture found for model, creating default white texture" << std::endl;
            auto defaultTexture = std::make_shared<Texture>();
            if (defaultTexture->CreateDefault(device, 0xFFFFFFFF)) {  // White color
                m_texture = defaultTexture;
                std::cout << "Created default white texture" << std::endl;
            } else {
                std::cerr << "Failed to create default texture" << std::endl;
            }
        }
#endif

        std::cout << "Loaded model: " << filepath << " (" << m_meshes.size() << " meshes)" << std::endl;
        return true;
    }

    void Model::Render(ID3D11DeviceContext* context) {
        // Always bind texture (should have default if none was loaded)
        if (m_texture) {
            m_texture->Bind(context, 0);
        } else {
            // Fallback: bind null texture (shader will use default color)
            ID3D11ShaderResourceView* nullSRV = nullptr;
            context->PSSetShaderResources(0, 1, &nullSRV);
        }

        for (auto& mesh : m_meshes) {
            mesh->Render(context);
        }
    }

    void Model::Shutdown() {
        m_meshes.clear();
        m_texture.reset();
    }

    void Model::SetTexture(std::shared_ptr<Texture> texture) {
        m_texture = texture;
    }

    void Model::AddMesh(std::unique_ptr<Mesh> mesh) {
        if (mesh) {
            m_meshes.push_back(std::move(mesh));
        }
    }
}

