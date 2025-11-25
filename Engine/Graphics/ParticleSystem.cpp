#include "ParticleSystem.h"
#include <d3dcompiler.h>
#include <random>
#include <algorithm>

namespace Engine {
    ParticleSystem::ParticleSystem()
        : m_spawnTimer(0.0f)
        , m_initialized(false)
    {
    }

    ParticleSystem::~ParticleSystem() {
        Shutdown();
    }

    bool ParticleSystem::Initialize(ID3D11Device* device) {
        if (m_initialized) {
            return true;
        }

        // Create simple quad for particles (billboard)
        struct ParticleVertex {
            XMFLOAT3 position;
            XMFLOAT2 texCoord;
        };

        ParticleVertex vertices[] = {
            { XMFLOAT3(-0.5f, -0.5f, 0.0f), XMFLOAT2(0.0f, 1.0f) },
            { XMFLOAT3(-0.5f, 0.5f, 0.0f), XMFLOAT2(0.0f, 0.0f) },
            { XMFLOAT3(0.5f, -0.5f, 0.0f), XMFLOAT2(1.0f, 1.0f) },
            { XMFLOAT3(0.5f, 0.5f, 0.0f), XMFLOAT2(1.0f, 0.0f) }
        };

        unsigned int indices[] = { 0, 1, 2, 1, 3, 2 };

        // Create vertex buffer
        D3D11_BUFFER_DESC vbDesc = {};
        vbDesc.Usage = D3D11_USAGE_DEFAULT;
        vbDesc.ByteWidth = sizeof(vertices);
        vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        vbDesc.CPUAccessFlags = 0;

        D3D11_SUBRESOURCE_DATA vbData = {};
        vbData.pSysMem = vertices;

        HRESULT hr = device->CreateBuffer(&vbDesc, &vbData, m_vertexBuffer.GetAddressOf());
        if (FAILED(hr)) {
            return false;
        }

        // Create index buffer
        D3D11_BUFFER_DESC ibDesc = {};
        ibDesc.Usage = D3D11_USAGE_DEFAULT;
        ibDesc.ByteWidth = sizeof(indices);
        ibDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
        ibDesc.CPUAccessFlags = 0;

        D3D11_SUBRESOURCE_DATA ibData = {};
        ibData.pSysMem = indices;

        hr = device->CreateBuffer(&ibDesc, &ibData, m_indexBuffer.GetAddressOf());
        if (FAILED(hr)) {
            return false;
        }

        // Create blend state for additive blending
        D3D11_BLEND_DESC blendDesc = {};
        blendDesc.RenderTarget[0].BlendEnable = TRUE;
        blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
        blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;
        blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
        blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
        blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
        blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
        blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

        hr = device->CreateBlendState(&blendDesc, m_blendState.GetAddressOf());
        if (FAILED(hr)) {
            return false;
        }

        // For now, use existing shader system
        // In a full implementation, you'd create particle-specific shaders
        m_initialized = true;
        return true;
    }

    void ParticleSystem::Update(float deltaTime) {
        m_spawnTimer += deltaTime;

        // Update emitters and spawn particles
        for (auto& emitter : m_emitters) {
            if (!emitter.enabled) {
                continue;
            }

            // Spawn new particles
            float spawnInterval = 1.0f / emitter.spawnRate;
            while (m_spawnTimer >= spawnInterval && m_particles.size() < static_cast<size_t>(emitter.maxParticles)) {
                SpawnParticle(emitter);
                m_spawnTimer -= spawnInterval;
            }

            // Update existing particles
            for (auto& particle : m_particles) {
                UpdateParticle(particle, deltaTime, emitter);
            }
        }

        // Remove dead particles
        m_particles.erase(
            std::remove_if(m_particles.begin(), m_particles.end(),
                [](const Particle& p) { return p.life <= 0.0f; }),
            m_particles.end()
        );

        if (m_spawnTimer >= 1.0f) {
            m_spawnTimer = 0.0f;
        }
    }

    void ParticleSystem::SpawnParticle(ParticleEmitter& emitter) {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_real_distribution<float> dis(0.0f, 1.0f);

        Particle particle;
        particle.position = emitter.position;
        
        // Random velocity
        particle.velocity.x = emitter.velocityMin.x + (emitter.velocityMax.x - emitter.velocityMin.x) * dis(gen);
        particle.velocity.y = emitter.velocityMin.y + (emitter.velocityMax.y - emitter.velocityMin.y) * dis(gen);
        particle.velocity.z = emitter.velocityMin.z + (emitter.velocityMax.z - emitter.velocityMin.z) * dis(gen);
        
        particle.acceleration = emitter.acceleration;
        particle.color = emitter.colorStart;
        particle.maxLife = emitter.lifeMin + (emitter.lifeMax - emitter.lifeMin) * dis(gen);
        particle.life = particle.maxLife;
        particle.size = emitter.sizeStart;
        particle.rotation = 0.0f;
        particle.rotationSpeed = (dis(gen) - 0.5f) * 5.0f;

        m_particles.push_back(particle);
    }

    void ParticleSystem::UpdateParticle(Particle& particle, float deltaTime, const ParticleEmitter& emitter) {
        // Update physics
        particle.velocity.x += particle.acceleration.x * deltaTime;
        particle.velocity.y += particle.acceleration.y * deltaTime;
        particle.velocity.z += particle.acceleration.z * deltaTime;
        
        particle.position.x += particle.velocity.x * deltaTime;
        particle.position.y += particle.velocity.y * deltaTime;
        particle.position.z += particle.velocity.z * deltaTime;

        // Update life
        particle.life -= deltaTime;
        if (particle.life < 0.0f) {
            particle.life = 0.0f;
        }

        // Interpolate color and size
        float lifeRatio = particle.life / particle.maxLife;
        particle.color.x = emitter.colorStart.x + (emitter.colorEnd.x - emitter.colorStart.x) * (1.0f - lifeRatio);
        particle.color.y = emitter.colorStart.y + (emitter.colorEnd.y - emitter.colorStart.y) * (1.0f - lifeRatio);
        particle.color.z = emitter.colorStart.z + (emitter.colorEnd.z - emitter.colorStart.z) * (1.0f - lifeRatio);
        particle.color.w = emitter.colorStart.w + (emitter.colorEnd.w - emitter.colorStart.w) * (1.0f - lifeRatio);
        
        particle.size = emitter.sizeStart + (emitter.sizeEnd - emitter.sizeStart) * (1.0f - lifeRatio);
        particle.rotation += particle.rotationSpeed * deltaTime;
    }

    void ParticleSystem::Render(ID3D11DeviceContext* context, const XMMATRIX& view, const XMMATRIX& projection) {
        if (!m_initialized || m_particles.empty()) {
            return;
        }

        // Set blend state
        float blendFactor[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
        context->OMSetBlendState(m_blendState.Get(), blendFactor, 0xffffffff);

        // Set vertex and index buffers
        UINT stride = sizeof(XMFLOAT3) + sizeof(XMFLOAT2);
        UINT offset = 0;
        context->IASetVertexBuffers(0, 1, m_vertexBuffer.GetAddressOf(), &stride, &offset);
        context->IASetIndexBuffer(m_indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

        // Render each particle (simplified - in full implementation, use instancing)
        // For now, this is a placeholder
        // Full implementation would use geometry shader for billboarding and instancing

        // Reset blend state
        context->OMSetBlendState(nullptr, nullptr, 0xffffffff);
    }

    void ParticleSystem::Shutdown() {
        m_vertexBuffer.Reset();
        m_indexBuffer.Reset();
        m_inputLayout.Reset();
        m_vertexShader.Reset();
        m_pixelShader.Reset();
        m_geometryShader.Reset();
        m_blendState.Reset();
        m_particles.clear();
        m_emitters.clear();
        m_initialized = false;
    }

    void ParticleSystem::AddEmitter(const ParticleEmitter& emitter) {
        m_emitters.push_back(emitter);
    }

    void ParticleSystem::RemoveEmitter(size_t index) {
        if (index < m_emitters.size()) {
            m_emitters.erase(m_emitters.begin() + index);
        }
    }

    void ParticleSystem::ClearEmitters() {
        m_emitters.clear();
        m_particles.clear();
    }

    ParticleEmitter& ParticleSystem::GetEmitter(size_t index) {
        static ParticleEmitter dummy;
        if (index < m_emitters.size()) {
            return m_emitters[index];
        }
        return dummy;
    }
}

