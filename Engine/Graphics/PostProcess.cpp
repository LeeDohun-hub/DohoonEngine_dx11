#include "PostProcess.h"
#include <iostream>

namespace Engine {
    PostProcessor::PostProcessor()
        : m_width(0)
        , m_height(0)
        , m_enabledEffects(0)
        , m_bloomIntensity(1.0f)
        , m_bloomThreshold(0.8f)
        , m_ssaoRadius(0.5f)
        , m_ssaoSamples(16)
        , m_initialized(false)
    {
    }

    PostProcessor::~PostProcessor() {
        Shutdown();
    }

    bool PostProcessor::Initialize(ID3D11Device* device, int width, int height) {
        if (m_initialized) {
            return true;
        }

        m_width = width;
        m_height = height;

        if (!CreateRenderTargets(device, width, height)) {
            return false;
        }

        m_initialized = true;
        std::cout << "Post-processor initialized" << std::endl;
        return true;
    }

    void PostProcessor::Shutdown() {
        m_sceneTexture.Reset();
        m_sceneRTV.Reset();
        m_sceneSRV.Reset();
        m_bloomTexture.Reset();
        m_bloomRTV.Reset();
        m_bloomSRV.Reset();
        m_depthTexture.Reset();
        m_depthDSV.Reset();
        m_depthSRV.Reset();
        m_bloomExtractShader.Reset();
        m_bloomBlurShader.Reset();
        m_bloomCombineShader.Reset();
        m_ssaoShader.Reset();
        m_initialized = false;
    }

    void PostProcessor::Resize(ID3D11Device* device, int width, int height) {
        if (m_width == width && m_height == height) {
            return;
        }

        Shutdown();
        Initialize(device, width, height);
    }

    bool PostProcessor::CreateRenderTargets(ID3D11Device* device, int width, int height) {
        // Create scene render target
        D3D11_TEXTURE2D_DESC textureDesc = {};
        textureDesc.Width = width;
        textureDesc.Height = height;
        textureDesc.MipLevels = 1;
        textureDesc.ArraySize = 1;
        textureDesc.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        textureDesc.SampleDesc.Count = 1;
        textureDesc.SampleDesc.Quality = 0;
        textureDesc.Usage = D3D11_USAGE_DEFAULT;
        textureDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        textureDesc.CPUAccessFlags = 0;
        textureDesc.MiscFlags = 0;

        HRESULT hr = device->CreateTexture2D(&textureDesc, nullptr, m_sceneTexture.GetAddressOf());
        if (FAILED(hr)) {
            return false;
        }

        hr = device->CreateRenderTargetView(m_sceneTexture.Get(), nullptr, m_sceneRTV.GetAddressOf());
        if (FAILED(hr)) {
            return false;
        }

        hr = device->CreateShaderResourceView(m_sceneTexture.Get(), nullptr, m_sceneSRV.GetAddressOf());
        if (FAILED(hr)) {
            return false;
        }

        // Create bloom render target
        hr = device->CreateTexture2D(&textureDesc, nullptr, m_bloomTexture.GetAddressOf());
        if (FAILED(hr)) {
            return false;
        }

        hr = device->CreateRenderTargetView(m_bloomTexture.Get(), nullptr, m_bloomRTV.GetAddressOf());
        if (FAILED(hr)) {
            return false;
        }

        hr = device->CreateShaderResourceView(m_bloomTexture.Get(), nullptr, m_bloomSRV.GetAddressOf());
        if (FAILED(hr)) {
            return false;
        }

        // Create depth texture for SSAO
        textureDesc.Format = DXGI_FORMAT_R24G8_TYPELESS;
        textureDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE;

        hr = device->CreateTexture2D(&textureDesc, nullptr, m_depthTexture.GetAddressOf());
        if (FAILED(hr)) {
            return false;
        }

        D3D11_DEPTH_STENCIL_VIEW_DESC dsvDesc = {};
        dsvDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
        dsvDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
        dsvDesc.Texture2D.MipSlice = 0;

        hr = device->CreateDepthStencilView(m_depthTexture.Get(), &dsvDesc, m_depthDSV.GetAddressOf());
        if (FAILED(hr)) {
            return false;
        }

        D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
        srvDesc.Format = DXGI_FORMAT_R24_UNORM_X8_TYPELESS;
        srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
        srvDesc.Texture2D.MipLevels = 1;
        srvDesc.Texture2D.MostDetailedMip = 0;

        hr = device->CreateShaderResourceView(m_depthTexture.Get(), &srvDesc, m_depthSRV.GetAddressOf());
        if (FAILED(hr)) {
            return false;
        }

        return true;
    }

    void PostProcessor::BeginFrame(ID3D11DeviceContext* context) {
        if (!m_initialized) {
            return;
        }

        // Set scene render target
        context->OMSetRenderTargets(1, m_sceneRTV.GetAddressOf(), m_depthDSV.Get());
        
        // Clear
        float clearColor[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
        context->ClearRenderTargetView(m_sceneRTV.Get(), clearColor);
        context->ClearDepthStencilView(m_depthDSV.Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
    }

    void PostProcessor::EndFrame(ID3D11DeviceContext* context) {
        // Reset render targets
        context->OMSetRenderTargets(0, nullptr, nullptr);
    }

    void PostProcessor::ApplyEffects(ID3D11DeviceContext* context, ID3D11RenderTargetView* finalTarget) {
        if (!m_initialized) {
            return;
        }

        // For now, just copy scene to final target
        // Full implementation would apply bloom, SSAO, etc.
        context->OMSetRenderTargets(1, &finalTarget, nullptr);
        
        // In full implementation, would render fullscreen quad with post-process shaders
        // For now, this is a placeholder
    }

    void PostProcessor::EnableEffect(PostProcessEffect effect, bool enable) {
        if (enable) {
            m_enabledEffects |= static_cast<int>(effect);
        } else {
            m_enabledEffects &= ~static_cast<int>(effect);
        }
    }

    bool PostProcessor::IsEffectEnabled(PostProcessEffect effect) const {
        return (m_enabledEffects & static_cast<int>(effect)) != 0;
    }
}

