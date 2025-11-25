#pragma once

#include <d3d11.h>
#include <wrl/client.h>
#include <string>
#include <memory>

using Microsoft::WRL::ComPtr;

namespace Engine {
    class Texture {
    public:
        Texture();
        ~Texture();

        bool LoadFromFile(ID3D11Device* device, const std::string& filepath);
        bool CreateDefault(ID3D11Device* device, UINT color = 0xFFFFFFFF);  // Create 1x1 texture with specified color
        void Bind(ID3D11DeviceContext* context, UINT slot = 0);
        void Shutdown();

        ID3D11ShaderResourceView* GetShaderResourceView() const { return m_shaderResourceView.Get(); }

    private:
        ComPtr<ID3D11ShaderResourceView> m_shaderResourceView;
        ComPtr<ID3D11SamplerState> m_samplerState;
    };
}

