#pragma once

#include "../Engine/Core/Game.h"
#include "../Engine/Core/Scene.h"
#include "../Engine/Core/Camera.h"
#include "../Engine/Core/ResourceManager.h"
#include "../Engine/Graphics/Shader.h"
#include "../Engine/Graphics/ConstantBuffer.h"
#include "../Engine/Graphics/Light.h"
#include "../Engine/Graphics/LightBuffer.h"
#include "../Engine/Graphics/ParticleSystem.h"
#include "../Engine/Graphics/PostProcess.h"
#include "../Engine/Graphics/ShaderEditor.h"
#include "../Engine/Physics/PhysicsWorld.h"
#include "../Engine/Audio/AudioSystem.h"
#include "../Engine/Animation/Animation.h"
#include <memory>

namespace Engine {
    class ExampleGame : public Game {
    public:
        ExampleGame();
        ~ExampleGame() override;

        bool Initialize(const std::wstring& title, int width, int height) override;
        void Update(float deltaTime) override;
        void Render() override;

    private:
        bool InitializeResources();
        void CreateGroundPlane();
        void SetupDefaultLighting();
        void UpdateLightBuffer();
        void RenderUI();  // ImGui UI rendering
        void HandleDragDrop();  // Handle dropped files

        std::unique_ptr<Scene> m_scene;
        std::shared_ptr<Camera> m_camera;
        std::unique_ptr<Shader> m_shader;
        std::unique_ptr<ConstantBuffer> m_matrixBuffer;
        std::unique_ptr<ConstantBuffer> m_lightBuffer;
        float m_rotation;
        
        // Systems
        std::unique_ptr<ParticleSystem> m_particleSystem;
        std::unique_ptr<PhysicsWorld> m_physicsWorld;
        std::unique_ptr<PostProcessor> m_postProcessor;
        
        // UI state
        std::shared_ptr<GameObject> m_selectedObject;
        bool m_showModelProperties = true;
        bool m_showLightingPanel = true;
        bool m_showParticlePanel = true;
        bool m_showPhysicsPanel = true;
        bool m_showPostProcessPanel = true;
        bool m_showShaderEditor = true;
        
        // Object manipulation state
        bool m_isRotatingObject = false;
        bool m_isTranslatingObject = false;
        bool m_isScalingObject = false;
        int m_lastMouseX = 0;
        int m_lastMouseY = 0;
    };
}

