#pragma once

#include <d3d11.h>
#include <dxgi.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <memory>

using Microsoft::WRL::ComPtr;

namespace Engine {
    class Window;

    class Renderer {
    public:
        Renderer();
        ~Renderer();

        bool Initialize(Window* window);
        void Shutdown();
        void BeginFrame();
        void EndFrame();
        void Clear(float r = 0.0f, float g = 0.0f, float b = 0.0f, float a = 1.0f);

        ID3D11Device* GetDevice() const { return m_device.Get(); }
        ID3D11DeviceContext* GetContext() const { return m_context.Get(); }
        IDXGISwapChain* GetSwapChain() const { return m_swapChain.Get(); }
        ID3D11SamplerState* GetDefaultSampler() const { return m_defaultSamplerState.Get(); }

        void Resize(int width, int height);

    private:
        bool CreateDeviceAndSwapChain(Window* window);
        bool CreateRenderTargetView();
        bool CreateDepthStencilView(int width, int height);
        void SetViewport(int width, int height);

        ComPtr<ID3D11Device> m_device;
        ComPtr<ID3D11DeviceContext> m_context;
        ComPtr<IDXGISwapChain> m_swapChain;
        ComPtr<ID3D11RenderTargetView> m_renderTargetView;
        ComPtr<ID3D11DepthStencilView> m_depthStencilView;
        ComPtr<ID3D11Texture2D> m_depthStencilBuffer;
        ComPtr<ID3D11DepthStencilState> m_depthStencilState;
        ComPtr<ID3D11RasterizerState> m_rasterizerState;
        ComPtr<ID3D11SamplerState> m_defaultSamplerState;

        int m_width;
        int m_height;
    };
}

