#include "Renderer.h"
#include "Window.h"
#include "../Graphics/ImGuiManager.h"
#include <iostream>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")

namespace Engine {
    Renderer::Renderer()
        : m_width(0)
        , m_height(0)
    {
    }

    Renderer::~Renderer() {
        Shutdown();
    }

    bool Renderer::Initialize(Window* window) {
        if (!window) {
            std::cerr << "Window is null" << std::endl;
            return false;
        }

        m_width = window->GetWidth();
        m_height = window->GetHeight();

        if (!CreateDeviceAndSwapChain(window)) {
            std::cerr << "Failed to create device and swap chain" << std::endl;
            return false;
        }

        if (!CreateRenderTargetView()) {
            std::cerr << "Failed to create render target view" << std::endl;
            return false;
        }

        if (!CreateDepthStencilView(m_width, m_height)) {
            std::cerr << "Failed to create depth stencil view" << std::endl;
            return false;
        }

        SetViewport(m_width, m_height);

        // Initialize ImGui
        ImGuiManager::GetInstance().Initialize(m_device.Get(), m_context.Get(), window->GetHandle());

        return true;
    }

    void Renderer::Shutdown() {
        // Shutdown ImGui
        ImGuiManager::GetInstance().Shutdown();
        
        m_defaultSamplerState.Reset();
        m_rasterizerState.Reset();
        m_depthStencilState.Reset();
        m_depthStencilBuffer.Reset();
        m_depthStencilView.Reset();
        m_renderTargetView.Reset();
        m_swapChain.Reset();
        m_context.Reset();
        m_device.Reset();
    }

    void Renderer::BeginFrame() {
        // Begin ImGui frame
        ImGuiManager::GetInstance().BeginFrame();
        
        // Ensure render target is set
        if (m_renderTargetView && m_depthStencilView) {
            m_context->OMSetRenderTargets(1, m_renderTargetView.GetAddressOf(), m_depthStencilView.Get());
        }
        // Always bind default sampler to avoid warnings
        if (m_defaultSamplerState) {
            m_context->PSSetSamplers(0, 1, m_defaultSamplerState.GetAddressOf());
        }
        Clear(0.2f, 0.3f, 0.4f, 1.0f);  // Clear to a blue-gray color so we can see if rendering works
    }

    void Renderer::EndFrame() {
        // End ImGui frame and render
        ImGuiManager::GetInstance().EndFrame();
        ImGuiManager::GetInstance().Render();
        
        if (m_swapChain) {
            HRESULT hr = m_swapChain->Present(1, 0); // VSync enabled
            if (FAILED(hr)) {
                // Handle device lost or removed
                if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
                    std::cerr << "Device lost or removed during Present. HRESULT: " << std::hex << hr << std::endl;
                }
            }
        }
    }

    void Renderer::Clear(float r, float g, float b, float a) {
        float clearColor[4] = { r, g, b, a };
        if (m_renderTargetView) {
            m_context->ClearRenderTargetView(m_renderTargetView.Get(), clearColor);
        }
        if (m_depthStencilView) {
            m_context->ClearDepthStencilView(m_depthStencilView.Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
        }
    }

    void Renderer::Resize(int width, int height) {
        if (width == 0 || height == 0) return;

        m_width = width;
        m_height = height;

        m_context->OMSetRenderTargets(0, nullptr, nullptr);
        m_renderTargetView.Reset();
        m_depthStencilView.Reset();
        m_depthStencilBuffer.Reset();

        HRESULT hr = m_swapChain->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0);
        if (FAILED(hr)) {
            std::cerr << "Failed to resize swap chain buffers" << std::endl;
            return;
        }

        CreateRenderTargetView();
        CreateDepthStencilView(width, height);
        SetViewport(width, height);
    }

    bool Renderer::CreateDeviceAndSwapChain(Window* window) {
        // Try to use Flip model swap chain (modern approach)
        // If it fails, fall back to legacy discard model
        DXGI_SWAP_CHAIN_DESC swapChainDesc = {};
        swapChainDesc.BufferCount = 2;  // Flip model requires at least 2 buffers
        swapChainDesc.BufferDesc.Width = m_width;
        swapChainDesc.BufferDesc.Height = m_height;
        swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        swapChainDesc.BufferDesc.RefreshRate.Numerator = 60;
        swapChainDesc.BufferDesc.RefreshRate.Denominator = 1;
        swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        swapChainDesc.OutputWindow = window->GetHandle();
        swapChainDesc.SampleDesc.Count = 1;
        swapChainDesc.SampleDesc.Quality = 0;
        swapChainDesc.Windowed = TRUE;
        swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;  // Modern flip model
        swapChainDesc.Flags = 0;

        UINT createDeviceFlags = 0;
        // Disable debug layer for Intel graphics compatibility
        // Intel drivers have issues with debug layer causing exceptions
        // Uncomment the following line if you need debug information (may cause crashes on Intel)
        // #ifdef _DEBUG
        //     createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
        // #endif

        // Add flag to prevent GPU timeout on Intel drivers
        createDeviceFlags |= D3D11_CREATE_DEVICE_PREVENT_INTERNAL_THREADING_OPTIMIZATIONS;

        D3D_FEATURE_LEVEL featureLevels[] = {
            D3D_FEATURE_LEVEL_11_1,
            D3D_FEATURE_LEVEL_11_0,
            D3D_FEATURE_LEVEL_10_1,
            D3D_FEATURE_LEVEL_10_0
        };

        D3D_FEATURE_LEVEL featureLevel;

        // Try hardware first
        HRESULT hr = D3D11CreateDeviceAndSwapChain(
            nullptr,
            D3D_DRIVER_TYPE_HARDWARE,
            nullptr,
            createDeviceFlags,
            featureLevels,
            ARRAYSIZE(featureLevels),
            D3D11_SDK_VERSION,
            &swapChainDesc,
            m_swapChain.GetAddressOf(),
            m_device.GetAddressOf(),
            &featureLevel,
            m_context.GetAddressOf()
        );

        // If flip model fails, try legacy discard model
        if (FAILED(hr)) {
            std::cerr << "Failed to create flip model swap chain, trying legacy model. HRESULT: " << std::hex << hr << std::endl;
            
            // Fallback to legacy discard model
            swapChainDesc.BufferCount = 1;
            swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
            swapChainDesc.Flags = 0;
            
            hr = D3D11CreateDeviceAndSwapChain(
                nullptr,
                D3D_DRIVER_TYPE_HARDWARE,
                nullptr,
                createDeviceFlags,
                featureLevels,
                ARRAYSIZE(featureLevels),
                D3D11_SDK_VERSION,
                &swapChainDesc,
                m_swapChain.GetAddressOf(),
                m_device.GetAddressOf(),
                &featureLevel,
                m_context.GetAddressOf()
            );
            
            if (FAILED(hr)) {
                std::cerr << "Failed to create device with hardware, trying WARP (software) renderer. HRESULT: " << std::hex << hr << std::endl;
                
                // Last resort: Use WARP (software) renderer
                hr = D3D11CreateDeviceAndSwapChain(
                    nullptr,
                    D3D_DRIVER_TYPE_WARP,
                    nullptr,
                    createDeviceFlags,
                    featureLevels,
                    ARRAYSIZE(featureLevels),
                    D3D11_SDK_VERSION,
                    &swapChainDesc,
                    m_swapChain.GetAddressOf(),
                    m_device.GetAddressOf(),
                    &featureLevel,
                    m_context.GetAddressOf()
                );
                
                if (FAILED(hr)) {
                    std::cerr << "Failed to create device and swap chain even with WARP. HRESULT: " << std::hex << hr << std::endl;
                    return false;
                }
                
                std::cout << "Using WARP (software) renderer" << std::endl;
            } else {
                std::cout << "Using legacy swap chain model (discard)" << std::endl;
            }
        } else {
            std::cout << "Using modern flip model swap chain" << std::endl;
        }

        return true;
    }

    bool Renderer::CreateRenderTargetView() {
        ComPtr<ID3D11Texture2D> backBuffer;
        HRESULT hr = m_swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(backBuffer.GetAddressOf()));
        if (FAILED(hr)) {
            std::cerr << "Failed to get back buffer" << std::endl;
            return false;
        }

        hr = m_device->CreateRenderTargetView(backBuffer.Get(), nullptr, m_renderTargetView.GetAddressOf());
        if (FAILED(hr)) {
            std::cerr << "Failed to create render target view" << std::endl;
            return false;
        }

        m_context->OMSetRenderTargets(1, m_renderTargetView.GetAddressOf(), m_depthStencilView.Get());

        return true;
    }

    bool Renderer::CreateDepthStencilView(int width, int height) {
        D3D11_TEXTURE2D_DESC depthStencilDesc = {};
        depthStencilDesc.Width = width;
        depthStencilDesc.Height = height;
        depthStencilDesc.MipLevels = 1;
        depthStencilDesc.ArraySize = 1;
        depthStencilDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
        depthStencilDesc.SampleDesc.Count = 1;
        depthStencilDesc.SampleDesc.Quality = 0;
        depthStencilDesc.Usage = D3D11_USAGE_DEFAULT;
        depthStencilDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
        depthStencilDesc.CPUAccessFlags = 0;
        depthStencilDesc.MiscFlags = 0;

        HRESULT hr = m_device->CreateTexture2D(&depthStencilDesc, nullptr, m_depthStencilBuffer.GetAddressOf());
        if (FAILED(hr)) {
            std::cerr << "Failed to create depth stencil buffer" << std::endl;
            return false;
        }

        D3D11_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc = {};
        depthStencilViewDesc.Format = depthStencilDesc.Format;
        depthStencilViewDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
        depthStencilViewDesc.Texture2D.MipSlice = 0;

        hr = m_device->CreateDepthStencilView(m_depthStencilBuffer.Get(), &depthStencilViewDesc, m_depthStencilView.GetAddressOf());
        if (FAILED(hr)) {
            std::cerr << "Failed to create depth stencil view" << std::endl;
            return false;
        }

        // Create depth stencil state
        D3D11_DEPTH_STENCIL_DESC depthStencilStateDesc = {};
        depthStencilStateDesc.DepthEnable = TRUE;
        depthStencilStateDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
        depthStencilStateDesc.DepthFunc = D3D11_COMPARISON_LESS;
        depthStencilStateDesc.StencilEnable = FALSE;

        hr = m_device->CreateDepthStencilState(&depthStencilStateDesc, m_depthStencilState.GetAddressOf());
        if (FAILED(hr)) {
            std::cerr << "Failed to create depth stencil state" << std::endl;
            return false;
        }

        m_context->OMSetDepthStencilState(m_depthStencilState.Get(), 1);

        // Create rasterizer state
        D3D11_RASTERIZER_DESC rasterizerDesc = {};
        rasterizerDesc.FillMode = D3D11_FILL_SOLID;
        rasterizerDesc.CullMode = D3D11_CULL_NONE;  // Disable culling to see both sides
        rasterizerDesc.FrontCounterClockwise = FALSE;
        rasterizerDesc.DepthBias = 0;
        rasterizerDesc.DepthBiasClamp = 0.0f;
        rasterizerDesc.SlopeScaledDepthBias = 0.0f;
        rasterizerDesc.DepthClipEnable = TRUE;
        rasterizerDesc.ScissorEnable = FALSE;
        rasterizerDesc.MultisampleEnable = FALSE;
        rasterizerDesc.AntialiasedLineEnable = FALSE;

        hr = m_device->CreateRasterizerState(&rasterizerDesc, m_rasterizerState.GetAddressOf());
        if (FAILED(hr)) {
            std::cerr << "Failed to create rasterizer state" << std::endl;
            return false;
        }

        m_context->RSSetState(m_rasterizerState.Get());

        // Create default sampler state
        D3D11_SAMPLER_DESC samplerDesc = {};
        samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
        samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
        samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
        samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
        samplerDesc.MinLOD = 0;
        samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

        hr = m_device->CreateSamplerState(&samplerDesc, m_defaultSamplerState.GetAddressOf());
        if (FAILED(hr)) {
            std::cerr << "Failed to create default sampler state" << std::endl;
            return false;
        }

        return true;
    }

    void Renderer::SetViewport(int width, int height) {
        D3D11_VIEWPORT viewport = {};
        viewport.TopLeftX = 0.0f;
        viewport.TopLeftY = 0.0f;
        viewport.Width = static_cast<float>(width);
        viewport.Height = static_cast<float>(height);
        viewport.MinDepth = 0.0f;
        viewport.MaxDepth = 1.0f;

        m_context->RSSetViewports(1, &viewport);
    }
}

