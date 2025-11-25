#pragma once

#include <d3d11.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <memory>

using Microsoft::WRL::ComPtr;
using namespace DirectX;

namespace Engine {
    class Renderer;

    enum class PostProcessEffect {
        None = 0,
        Bloom = 1,
        SSAO = 2,
        MotionBlur = 4,
        ToneMapping = 8
    };

    class PostProcessor {
    public:
        PostProcessor();
        ~PostProcessor();

        bool Initialize(ID3D11Device* device, int width, int height);
        void Shutdown();
        void Resize(ID3D11Device* device, int width, int height);

        void BeginFrame(ID3D11DeviceContext* context);
        void EndFrame(ID3D11DeviceContext* context);
        void ApplyEffects(ID3D11DeviceContext* context, ID3D11RenderTargetView* finalTarget);

        void EnableEffect(PostProcessEffect effect, bool enable = true);
        bool IsEffectEnabled(PostProcessEffect effect) const;

        // Effect parameters
        void SetBloomIntensity(float intensity) { m_bloomIntensity = intensity; }
        void SetBloomThreshold(float threshold) { m_bloomThreshold = threshold; }
        void SetSSAORadius(float radius) { m_ssaoRadius = radius; }
        void SetSSAOSamples(int samples) { m_ssaoSamples = samples; }

    private:
        bool CreateRenderTargets(ID3D11Device* device, int width, int height);
        void CreateBloomEffect(ID3D11Device* device);
        void CreateSSAOEffect(ID3D11Device* device);

        ComPtr<ID3D11Texture2D> m_sceneTexture;
        ComPtr<ID3D11RenderTargetView> m_sceneRTV;
        ComPtr<ID3D11ShaderResourceView> m_sceneSRV;

        ComPtr<ID3D11Texture2D> m_bloomTexture;
        ComPtr<ID3D11RenderTargetView> m_bloomRTV;
        ComPtr<ID3D11ShaderResourceView> m_bloomSRV;

        ComPtr<ID3D11Texture2D> m_depthTexture;
        ComPtr<ID3D11DepthStencilView> m_depthDSV;
        ComPtr<ID3D11ShaderResourceView> m_depthSRV;

        ComPtr<ID3D11PixelShader> m_bloomExtractShader;
        ComPtr<ID3D11PixelShader> m_bloomBlurShader;
        ComPtr<ID3D11PixelShader> m_bloomCombineShader;
        ComPtr<ID3D11PixelShader> m_ssaoShader;

        int m_width;
        int m_height;
        int m_enabledEffects;
        float m_bloomIntensity;
        float m_bloomThreshold;
        float m_ssaoRadius;
        int m_ssaoSamples;
        bool m_initialized;
    };
}

