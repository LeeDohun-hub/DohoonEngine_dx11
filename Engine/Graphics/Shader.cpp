#include "Shader.h"
#include <fstream>
#include <iostream>

namespace Engine {
    Shader::Shader() {
    }

    Shader::~Shader() {
    }

    bool Shader::LoadVertexShader(ID3D11Device* device, const std::wstring& filename, const std::string& entryPoint) {
        ID3DBlob* errorBlob = nullptr;
        ID3DBlob* shaderBlob = nullptr;

        if (!CompileShader(filename, entryPoint, "vs_5_0", &shaderBlob)) {
            return false;
        }

        HRESULT hr = device->CreateVertexShader(
            shaderBlob->GetBufferPointer(),
            shaderBlob->GetBufferSize(),
            nullptr,
            m_vertexShader.GetAddressOf()
        );

        if (FAILED(hr)) {
            std::cerr << "Failed to create vertex shader" << std::endl;
            shaderBlob->Release();
            return false;
        }

        m_vertexShaderBlob = shaderBlob;

        // Create input layout
        D3D11_INPUT_ELEMENT_DESC layout[] = {
            { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
            { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
            { "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 20, D3D11_INPUT_PER_VERTEX_DATA, 0 }
        };

        UINT numElements = ARRAYSIZE(layout);
        hr = device->CreateInputLayout(
            layout,
            numElements,
            shaderBlob->GetBufferPointer(),
            shaderBlob->GetBufferSize(),
            m_inputLayout.GetAddressOf()
        );

        if (FAILED(hr)) {
            std::cerr << "Failed to create input layout" << std::endl;
            return false;
        }

        return true;
    }

    bool Shader::LoadPixelShader(ID3D11Device* device, const std::wstring& filename, const std::string& entryPoint) {
        ID3DBlob* shaderBlob = nullptr;

        if (!CompileShader(filename, entryPoint, "ps_5_0", &shaderBlob)) {
            return false;
        }

        HRESULT hr = device->CreatePixelShader(
            shaderBlob->GetBufferPointer(),
            shaderBlob->GetBufferSize(),
            nullptr,
            m_pixelShader.GetAddressOf()
        );

        if (FAILED(hr)) {
            std::cerr << "Failed to create pixel shader" << std::endl;
            shaderBlob->Release();
            return false;
        }

        shaderBlob->Release();
        return true;
    }

    void Shader::SetShader(ID3D11DeviceContext* context) {
        context->IASetInputLayout(m_inputLayout.Get());
        context->VSSetShader(m_vertexShader.Get(), nullptr, 0);
        context->PSSetShader(m_pixelShader.Get(), nullptr, 0);
    }

    void Shader::UnsetShader(ID3D11DeviceContext* context) {
        context->IASetInputLayout(nullptr);
        context->VSSetShader(nullptr, nullptr, 0);
        context->PSSetShader(nullptr, nullptr, 0);
    }

    bool Shader::CompileShader(const std::wstring& filename, const std::string& entryPoint, const std::string& shaderModel, ID3DBlob** blob) {
        ID3DBlob* errorBlob = nullptr;

        // Read shader file
        std::ifstream shaderFile(filename, std::ios::in | std::ios::ate);
        if (!shaderFile.is_open()) {
            std::wcerr << L"Failed to open shader file: " << filename << std::endl;
            return false;
        }

        size_t fileSize = static_cast<size_t>(shaderFile.tellg());
        shaderFile.seekg(0, std::ios::beg);

        std::string shaderCode(fileSize, '\0');
        shaderFile.read(&shaderCode[0], fileSize);
        shaderFile.close();

        HRESULT hr = D3DCompile(
            shaderCode.c_str(),
            shaderCode.length(),
            nullptr,
            nullptr,
            nullptr,
            entryPoint.c_str(),
            shaderModel.c_str(),
            D3DCOMPILE_ENABLE_STRICTNESS | D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION,
            0,
            blob,
            &errorBlob
        );

        if (FAILED(hr)) {
            if (errorBlob) {
                std::cerr << "Shader compilation error: " << static_cast<const char*>(errorBlob->GetBufferPointer()) << std::endl;
                errorBlob->Release();
            }
            return false;
        }

        if (errorBlob) {
            errorBlob->Release();
        }

        return true;
    }
}

