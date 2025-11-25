#pragma once

#include <d3d11.h>
#include <DirectXMath.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;
using namespace DirectX;

namespace Engine {
    // Matrix buffer aligned to 16 bytes for HLSL constant buffers
    struct __declspec(align(16)) MatrixBuffer {
        XMFLOAT4X4 world;
        XMFLOAT4X4 view;
        XMFLOAT4X4 projection;
    };

    class ConstantBuffer {
    public:
        ConstantBuffer();
        ~ConstantBuffer();

        bool Initialize(ID3D11Device* device, UINT size);
        void Update(ID3D11DeviceContext* context, const void* data);
        void SetVSBuffer(ID3D11DeviceContext* context, UINT slot = 0);
        void SetPSBuffer(ID3D11DeviceContext* context, UINT slot = 0);
        void Shutdown();

    private:
        ComPtr<ID3D11Buffer> m_buffer;
        UINT m_size;
    };
}

