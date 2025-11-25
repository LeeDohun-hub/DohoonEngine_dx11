#include "ConstantBuffer.h"

namespace Engine {
    ConstantBuffer::ConstantBuffer()
        : m_size(0)
    {
    }

    ConstantBuffer::~ConstantBuffer() {
        Shutdown();
    }

    bool ConstantBuffer::Initialize(ID3D11Device* device, UINT size) {
        // Constant buffers must be aligned to 16 bytes
        m_size = (size + 15) & ~15;

        D3D11_BUFFER_DESC bufferDesc = {};
        bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
        bufferDesc.ByteWidth = m_size;
        bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        bufferDesc.MiscFlags = 0;
        bufferDesc.StructureByteStride = 0;

        HRESULT hr = device->CreateBuffer(&bufferDesc, nullptr, m_buffer.GetAddressOf());
        if (FAILED(hr)) {
            return false;
        }

        return true;
    }

    void ConstantBuffer::Update(ID3D11DeviceContext* context, const void* data) {
        D3D11_MAPPED_SUBRESOURCE mappedResource;
        HRESULT hr = context->Map(m_buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
        if (SUCCEEDED(hr)) {
            memcpy(mappedResource.pData, data, m_size);
            context->Unmap(m_buffer.Get(), 0);
        }
    }

    void ConstantBuffer::SetVSBuffer(ID3D11DeviceContext* context, UINT slot) {
        context->VSSetConstantBuffers(slot, 1, m_buffer.GetAddressOf());
    }

    void ConstantBuffer::SetPSBuffer(ID3D11DeviceContext* context, UINT slot) {
        context->PSSetConstantBuffers(slot, 1, m_buffer.GetAddressOf());
    }

    void ConstantBuffer::Shutdown() {
        m_buffer.Reset();
        m_size = 0;
    }
}

