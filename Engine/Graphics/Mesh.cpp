#include "Mesh.h"

namespace Engine {
    Mesh::Mesh()
        : m_vertexCount(0)
        , m_indexCount(0)
    {
    }

    Mesh::~Mesh() {
        Shutdown();
    }

    bool Mesh::Initialize(ID3D11Device* device, const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices) {
        m_vertexCount = static_cast<UINT>(vertices.size());
        m_indexCount = static_cast<UINT>(indices.size());

        // Create vertex buffer
        D3D11_BUFFER_DESC vertexBufferDesc = {};
        vertexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
        vertexBufferDesc.ByteWidth = sizeof(Vertex) * m_vertexCount;
        vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        vertexBufferDesc.CPUAccessFlags = 0;
        vertexBufferDesc.MiscFlags = 0;
        vertexBufferDesc.StructureByteStride = 0;

        D3D11_SUBRESOURCE_DATA vertexData = {};
        vertexData.pSysMem = vertices.data();
        vertexData.SysMemPitch = 0;
        vertexData.SysMemSlicePitch = 0;

        HRESULT hr = device->CreateBuffer(&vertexBufferDesc, &vertexData, m_vertexBuffer.GetAddressOf());
        if (FAILED(hr)) {
            return false;
        }

        // Create index buffer
        D3D11_BUFFER_DESC indexBufferDesc = {};
        indexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
        indexBufferDesc.ByteWidth = sizeof(unsigned int) * m_indexCount;
        indexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
        indexBufferDesc.CPUAccessFlags = 0;
        indexBufferDesc.MiscFlags = 0;
        indexBufferDesc.StructureByteStride = 0;

        D3D11_SUBRESOURCE_DATA indexData = {};
        indexData.pSysMem = indices.data();
        indexData.SysMemPitch = 0;
        indexData.SysMemSlicePitch = 0;

        hr = device->CreateBuffer(&indexBufferDesc, &indexData, m_indexBuffer.GetAddressOf());
        if (FAILED(hr)) {
            return false;
        }

        return true;
    }

    void Mesh::Render(ID3D11DeviceContext* context) {
        UINT stride = sizeof(Vertex);
        UINT offset = 0;

        context->IASetVertexBuffers(0, 1, m_vertexBuffer.GetAddressOf(), &stride, &offset);
        context->IASetIndexBuffer(m_indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        context->DrawIndexed(m_indexCount, 0, 0);
    }

    void Mesh::Shutdown() {
        m_indexBuffer.Reset();
        m_vertexBuffer.Reset();
        m_vertexCount = 0;
        m_indexCount = 0;
    }
}

