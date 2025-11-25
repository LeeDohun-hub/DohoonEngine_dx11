#pragma once

#include <d3d11.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <string>
#include <memory>

using Microsoft::WRL::ComPtr;

#pragma comment(lib, "d3dcompiler.lib")

namespace Engine {
    class Shader {
    public:
        Shader();
        ~Shader();

        bool LoadVertexShader(ID3D11Device* device, const std::wstring& filename, const std::string& entryPoint = "main");
        bool LoadPixelShader(ID3D11Device* device, const std::wstring& filename, const std::string& entryPoint = "main");
        void SetShader(ID3D11DeviceContext* context);
        void UnsetShader(ID3D11DeviceContext* context);

        ID3D11VertexShader* GetVertexShader() const { return m_vertexShader.Get(); }
        ID3D11PixelShader* GetPixelShader() const { return m_pixelShader.Get(); }
        ID3D11InputLayout* GetInputLayout() const { return m_inputLayout.Get(); }

    private:
        bool CompileShader(const std::wstring& filename, const std::string& entryPoint, const std::string& shaderModel, ID3DBlob** blob);

        ComPtr<ID3D11VertexShader> m_vertexShader;
        ComPtr<ID3D11PixelShader> m_pixelShader;
        ComPtr<ID3D11InputLayout> m_inputLayout;
        ComPtr<ID3DBlob> m_vertexShaderBlob;
    };
}

