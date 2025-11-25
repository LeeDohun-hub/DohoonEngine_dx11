#pragma once

#include <DirectXMath.h>
#include <d3d11.h>
#include <vector>
#include <memory>
#include <wrl/client.h>

using namespace DirectX;
using Microsoft::WRL::ComPtr;

namespace Engine {
    struct Particle {
        XMFLOAT3 position;
        XMFLOAT3 velocity;
        XMFLOAT3 acceleration;
        XMFLOAT4 color;
        float life;
        float maxLife;
        float size;
        float rotation;
        float rotationSpeed;
    };

    struct ParticleEmitter {
        XMFLOAT3 position;
        XMFLOAT3 velocityMin;
        XMFLOAT3 velocityMax;
        XMFLOAT3 acceleration;
        XMFLOAT4 colorStart;
        XMFLOAT4 colorEnd;
        float lifeMin;
        float lifeMax;
        float sizeStart;
        float sizeEnd;
        float spawnRate;  // Particles per second
        int maxParticles;
        bool enabled;
        
        ParticleEmitter()
            : position(0.0f, 0.0f, 0.0f)
            , velocityMin(-1.0f, 1.0f, -1.0f)
            , velocityMax(1.0f, 3.0f, 1.0f)
            , acceleration(0.0f, -9.8f, 0.0f)
            , colorStart(1.0f, 1.0f, 1.0f, 1.0f)
            , colorEnd(1.0f, 0.0f, 0.0f, 0.0f)
            , lifeMin(1.0f)
            , lifeMax(3.0f)
            , sizeStart(0.1f)
            , sizeEnd(0.05f)
            , spawnRate(10.0f)
            , maxParticles(1000)
            , enabled(true)
        {}
    };

    class ParticleSystem {
    public:
        ParticleSystem();
        ~ParticleSystem();

        bool Initialize(ID3D11Device* device);
        void Update(float deltaTime);
        void Render(ID3D11DeviceContext* context, const XMMATRIX& view, const XMMATRIX& projection);
        void Shutdown();

        void AddEmitter(const ParticleEmitter& emitter);
        void RemoveEmitter(size_t index);
        void ClearEmitters();
        ParticleEmitter& GetEmitter(size_t index);
        size_t GetEmitterCount() const { return m_emitters.size(); }
        size_t GetActiveParticleCount() const { return m_particles.size(); }

    private:
        void SpawnParticle(ParticleEmitter& emitter);
        void UpdateParticle(Particle& particle, float deltaTime, const ParticleEmitter& emitter);
        void CreateParticleMesh(ID3D11Device* device);

        std::vector<ParticleEmitter> m_emitters;
        std::vector<Particle> m_particles;

        // Rendering resources
        ComPtr<ID3D11Buffer> m_vertexBuffer;
        ComPtr<ID3D11Buffer> m_indexBuffer;
        ComPtr<ID3D11InputLayout> m_inputLayout;
        ComPtr<ID3D11VertexShader> m_vertexShader;
        ComPtr<ID3D11PixelShader> m_pixelShader;
        ComPtr<ID3D11GeometryShader> m_geometryShader;
        ComPtr<ID3D11BlendState> m_blendState;

        float m_spawnTimer;
        bool m_initialized;
    };
}

