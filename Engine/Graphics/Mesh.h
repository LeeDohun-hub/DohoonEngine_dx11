#pragma once

#include <d3d11.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <vector>

using Microsoft::WRL::ComPtr;

namespace Engine {
    struct Vertex {
        DirectX::XMFLOAT3 position;
        DirectX::XMFLOAT2 texCoord;
        DirectX::XMFLOAT3 normal;
    };

    class Mesh {
    public:
        Mesh();
        ~Mesh();

        bool Initialize(ID3D11Device* device, const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
        void Render(ID3D11DeviceContext* context);
        void Shutdown();

        UINT GetIndexCount() const { return m_indexCount; }

    private:
        ComPtr<ID3D11Buffer> m_vertexBuffer;
        ComPtr<ID3D11Buffer> m_indexBuffer;
        UINT m_vertexCount;
        UINT m_indexCount;
    };
}

