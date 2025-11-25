#include "Texture.h"
#include <filesystem>
#include <iostream>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

namespace Engine {
    Texture::Texture() {
    }

    Texture::~Texture() {
        Shutdown();
    }

    bool Texture::LoadFromFile(ID3D11Device* device, const std::string& filepath) {
        std::filesystem::path path(filepath);
        if (!std::filesystem::exists(path)) {
            std::cerr << "Texture file not found: " << filepath << std::endl;
            return false;
        }

        // Try to use DirectXTex if available (Windows SDK 10.0.19041.0+)
        // For now, create a simple fallback texture
        std::wstring wpath = path.wstring();
        
        // Note: For full texture support, you need DirectXTex library
        // DirectXTex is available in Windows SDK 10.0.19041.0 or later
        // Or you can use stb_image as an alternative
        
        // Create a simple 1x1 white texture as fallback
        D3D11_TEXTURE2D_DESC textureDesc = {};
        textureDesc.Width = 1;
        textureDesc.Height = 1;
        textureDesc.MipLevels = 1;
        textureDesc.ArraySize = 1;
        textureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        textureDesc.SampleDesc.Count = 1;
        textureDesc.SampleDesc.Quality = 0;
        textureDesc.Usage = D3D11_USAGE_DEFAULT;
        textureDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        textureDesc.CPUAccessFlags = 0;
        textureDesc.MiscFlags = 0;

        UINT whitePixel = 0xFFFFFFFF;
        D3D11_SUBRESOURCE_DATA initData = {};
        initData.pSysMem = &whitePixel;
        initData.SysMemPitch = 4;
        initData.SysMemSlicePitch = 4;

        ComPtr<ID3D11Texture2D> texture;
        HRESULT hr = device->CreateTexture2D(&textureDesc, &initData, texture.GetAddressOf());
        if (FAILED(hr)) {
            std::cerr << "Failed to create fallback texture" << std::endl;
            return false;
        }

        hr = device->CreateShaderResourceView(texture.Get(), nullptr, m_shaderResourceView.GetAddressOf());
        if (FAILED(hr)) {
            std::cerr << "Failed to create shader resource view" << std::endl;
            return false;
        }

        std::cout << "Loaded texture (fallback): " << filepath << std::endl;
        std::cout << "Note: For full texture support, integrate DirectXTex or stb_image" << std::endl;

        // Create sampler state
        D3D11_SAMPLER_DESC samplerDesc = {};
        samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
        samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
        samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
        samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
        samplerDesc.MinLOD = 0;
        samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

        hr = device->CreateSamplerState(&samplerDesc, m_samplerState.GetAddressOf());
        if (FAILED(hr)) {
            std::cerr << "Failed to create sampler state" << std::endl;
            return false;
        }

        return true;
    }

    bool Texture::CreateDefault(ID3D11Device* device, UINT color) {
        D3D11_TEXTURE2D_DESC textureDesc = {};
        textureDesc.Width = 1;
        textureDesc.Height = 1;
        textureDesc.MipLevels = 1;
        textureDesc.ArraySize = 1;
        textureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        textureDesc.SampleDesc.Count = 1;
        textureDesc.SampleDesc.Quality = 0;
        textureDesc.Usage = D3D11_USAGE_DEFAULT;
        textureDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        textureDesc.CPUAccessFlags = 0;
        textureDesc.MiscFlags = 0;

        D3D11_SUBRESOURCE_DATA initData = {};
        initData.pSysMem = &color;
        initData.SysMemPitch = 4;
        initData.SysMemSlicePitch = 4;

        ComPtr<ID3D11Texture2D> texture;
        HRESULT hr = device->CreateTexture2D(&textureDesc, &initData, texture.GetAddressOf());
        if (FAILED(hr)) {
            std::cerr << "Failed to create default texture" << std::endl;
            return false;
        }

        hr = device->CreateShaderResourceView(texture.Get(), nullptr, m_shaderResourceView.GetAddressOf());
        if (FAILED(hr)) {
            std::cerr << "Failed to create shader resource view for default texture" << std::endl;
            return false;
        }

        // Create sampler state
        D3D11_SAMPLER_DESC samplerDesc = {};
        samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
        samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
        samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
        samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
        samplerDesc.MinLOD = 0;
        samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

        hr = device->CreateSamplerState(&samplerDesc, m_samplerState.GetAddressOf());
        if (FAILED(hr)) {
            std::cerr << "Failed to create sampler state for default texture" << std::endl;
            return false;
        }

        return true;
    }

    void Texture::Bind(ID3D11DeviceContext* context, UINT slot) {
        context->PSSetShaderResources(slot, 1, m_shaderResourceView.GetAddressOf());
        context->PSSetSamplers(slot, 1, m_samplerState.GetAddressOf());
    }

    void Texture::Shutdown() {
        m_samplerState.Reset();
        m_shaderResourceView.Reset();
    }
}
