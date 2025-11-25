#include "ExampleGame.h"
#include "../Engine/Core/Renderer.h"
#include "../Engine/Core/Input.h"
#include "../Engine/Core/GameObject.h"
#include "../Engine/Core/ResourceManager.h"
#include "../Engine/Graphics/ConstantBuffer.h"
#include "../Engine/Graphics/LightBuffer.h"
#include "../Engine/Graphics/Light.h"
#include "../Engine/Graphics/ParticleSystem.h"
#include "../Engine/Graphics/PostProcess.h"
#include "../Engine/Graphics/ShaderEditor.h"
#include "../Engine/Physics/PhysicsWorld.h"
#include "../Engine/Audio/AudioSystem.h"
#include "../Engine/Animation/Animation.h"
#include "../Engine/Graphics/Model.h"
#include "../Engine/Graphics/Mesh.h"
#include "../Engine/Graphics/Texture.h"
#include "../Engine/Core/Profiler.h"
#ifdef IMGUI_ENABLED
#include <imgui.h>
#endif
#include <DirectXMath.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <filesystem>
#include <algorithm>
#ifndef NOMINMAX
#define NOMINMAX
#endif

using namespace DirectX;

namespace Engine {
    ExampleGame::ExampleGame()
        : m_rotation(0.0f)
    {
    }

    ExampleGame::~ExampleGame() {
    }

    bool ExampleGame::Initialize(const std::wstring& title, int width, int height) {
        if (!Game::Initialize(title, width, height)) {
            return false;
        }

        if (!InitializeResources()) {
            return false;
        }

        return true;
    }

    void ExampleGame::Update(float deltaTime) {
        // Handle drag and drop
        HandleDragDrop();
        
        // Update rotation (only if auto-rotate is enabled, controlled by UI)
        // m_rotation += deltaTime * 0.5f; // Rotate 0.5 radian per second

        // Camera controls
        float moveSpeed = 5.0f * deltaTime;
        float rotateSpeed = 1.0f * deltaTime;

        if (m_input->IsKeyDown('W')) {
            m_camera->MoveForward(moveSpeed);
        }
        if (m_input->IsKeyDown('S')) {
            m_camera->MoveForward(-moveSpeed);
        }
        if (m_input->IsKeyDown('A')) {
            m_camera->MoveRight(-moveSpeed);
        }
        if (m_input->IsKeyDown('D')) {
            m_camera->MoveRight(moveSpeed);
        }
        if (m_input->IsKeyDown('Q')) {
            m_camera->MoveUp(moveSpeed);
        }
        if (m_input->IsKeyDown('E')) {
            m_camera->MoveUp(-moveSpeed);
        }

        // Object manipulation (Unity-style)
        int mouseX, mouseY;
        m_input->GetMousePosition(mouseX, mouseY);
        int mouseDeltaX, mouseDeltaY;
        m_input->GetMouseDelta(mouseDeltaX, mouseDeltaY);
        
        // Check if ImGui is using the mouse (if so, don't manipulate objects)
        bool imguiUsingMouse = false;
#ifdef IMGUI_ENABLED
        ImGuiIO& io = ImGui::GetIO();
        imguiUsingMouse = io.WantCaptureMouse;
#endif
        
        // Check if we're manipulating an object
        bool altPressed = m_input->IsKeyDown(VK_MENU) || m_input->IsKeyDown(VK_LMENU) || m_input->IsKeyDown(VK_RMENU);
        bool rKeyPressed = m_input->IsKeyDown('R');
        bool tKeyPressed = m_input->IsKeyDown('T');
        bool sKeyPressed = m_input->IsKeyDown('S');
        
        // Object rotation mode (Alt + Mouse Drag or R + Mouse Drag)
        // Only if ImGui is not using the mouse and we have a selected object
        if (m_selectedObject && !imguiUsingMouse && (altPressed || rKeyPressed) && m_input->IsMouseButtonDown(0)) {
            if (!m_isRotatingObject) {
                m_isRotatingObject = true;
                m_lastMouseX = mouseX;
                m_lastMouseY = mouseY;
            }
            
            // Rotate object based on mouse movement
            float rotationSpeed = 0.01f; // Increased speed
            XMFLOAT3 currentRot = m_selectedObject->GetRotation();
            
            // Y-axis rotation (horizontal mouse movement)
            currentRot.y += mouseDeltaX * rotationSpeed;
            // X-axis rotation (vertical mouse movement)
            currentRot.x += mouseDeltaY * rotationSpeed;
            
            // Normalize rotation to -PI to PI range
            while (currentRot.x > XM_PI) currentRot.x -= 2.0f * XM_PI;
            while (currentRot.x < -XM_PI) currentRot.x += 2.0f * XM_PI;
            while (currentRot.y > XM_PI) currentRot.y -= 2.0f * XM_PI;
            while (currentRot.y < -XM_PI) currentRot.y += 2.0f * XM_PI;
            
            m_selectedObject->SetRotation(currentRot.x, currentRot.y, currentRot.z);
        } else if (!m_input->IsMouseButtonDown(0)) {
            m_isRotatingObject = false;
        }
        
        // Object translation mode (Alt + T + Mouse Drag)
        if (m_selectedObject && !imguiUsingMouse && altPressed && tKeyPressed && m_input->IsMouseButtonDown(0)) {
            if (!m_isTranslatingObject) {
                m_isTranslatingObject = true;
                m_lastMouseX = mouseX;
                m_lastMouseY = mouseY;
            }
            
            // Move object based on mouse movement
            float moveSpeed = 0.02f; // Increased speed
            XMFLOAT3 currentPos = m_selectedObject->GetPosition();
            currentPos.x += mouseDeltaX * moveSpeed;
            currentPos.y -= mouseDeltaY * moveSpeed; // Invert Y for intuitive movement
            
            m_selectedObject->SetPosition(currentPos.x, currentPos.y, currentPos.z);
        } else if (!m_input->IsMouseButtonDown(0)) {
            m_isTranslatingObject = false;
        }
        
        // Object scaling mode (Alt + S + Mouse Drag)
        if (m_selectedObject && !imguiUsingMouse && altPressed && sKeyPressed && m_input->IsMouseButtonDown(0)) {
            if (!m_isScalingObject) {
                m_isScalingObject = true;
                m_lastMouseX = mouseX;
                m_lastMouseY = mouseY;
            }
            
            // Scale object based on vertical mouse movement
            float scaleSpeed = 0.02f; // Increased speed
            XMFLOAT3 currentScale = m_selectedObject->GetScale();
            float scaleDelta = -mouseDeltaY * scaleSpeed; // Negative for intuitive scaling
            
            // Uniform scaling
            float newScale = currentScale.x + scaleDelta;
            if (newScale < 0.01f) newScale = 0.01f;
            if (newScale > 10.0f) newScale = 10.0f;
            
            m_selectedObject->SetScale(newScale);
        } else if (!m_input->IsMouseButtonDown(0)) {
            m_isScalingObject = false;
        }
        
        // Camera rotation (only if not manipulating object and ImGui is not using mouse)
        if (!imguiUsingMouse && !m_isRotatingObject && !m_isTranslatingObject && !m_isScalingObject) {
            if (m_input->IsMouseButtonDown(0)) {
                m_camera->Rotate(-mouseDeltaY * rotateSpeed * 0.001f, -mouseDeltaX * rotateSpeed * 0.001f, 0.0f);
            }
        }

        // Update camera
        m_camera->Update();
        
        // Update profiler
        Profiler::GetInstance().Update();
        Profiler::GetInstance().ResetDrawCalls();

        // Update particle system
        if (m_particleSystem) {
            m_particleSystem->Update(deltaTime);
        }

        // Update physics
        if (m_physicsWorld) {
            m_physicsWorld->Update(deltaTime);
        }

        // Update audio
        AudioSystem::GetInstance().Update();

        // Check for shader changes
        ShaderEditor::GetInstance().CheckForChanges();

        // Game object rotation is now controlled by UI, not auto-rotation

        // Exit on ESC key
        if (m_input->IsKeyPressed(VK_ESCAPE)) {
            // Signal to exit
        }
    }

    void ExampleGame::Render() {
        static bool firstRender = true;
        
        if (!m_scene || !m_camera || !m_shader || !m_matrixBuffer) {
            if (firstRender) {
                std::cerr << "Render: Missing required components!" << std::endl;
                if (!m_scene) std::cerr << "  - Scene is null" << std::endl;
                if (!m_camera) std::cerr << "  - Camera is null" << std::endl;
                if (!m_shader) std::cerr << "  - Shader is null" << std::endl;
                if (!m_matrixBuffer) std::cerr << "  - MatrixBuffer is null" << std::endl;
                firstRender = false;
            }
            return;
        }

        // Set up shader
        m_shader->SetShader(m_renderer->GetContext());

        // Render all game objects
        auto& gameObjects = m_scene->GetGameObjects();
        
        if (firstRender) {
            std::cout << "=== First Render ===" << std::endl;
            std::cout << "Game objects count: " << gameObjects.size() << std::endl;
            if (gameObjects.empty()) {
                std::cerr << "ERROR: No game objects to render!" << std::endl;
            } else {
                std::cout << "Rendering " << gameObjects.size() << " game object(s)" << std::endl;
            }
            firstRender = false;
        }

        for (auto& gameObject : gameObjects) {
            if (!gameObject) {
                std::cerr << "Render: Null game object found!" << std::endl;
                continue;
            }

            // Set up matrices
            MatrixBuffer matrices;
            
            XMMATRIX world = gameObject->GetWorldMatrix();
            XMMATRIX view = m_camera->GetViewMatrix();
            XMMATRIX projection = m_camera->GetProjectionMatrix();
            
            // Store matrices as float4x4 and transpose for HLSL
            // HLSL uses column-major, DirectXMath uses row-major
            XMStoreFloat4x4(&matrices.world, XMMatrixTranspose(world));
            XMStoreFloat4x4(&matrices.view, XMMatrixTranspose(view));
            XMStoreFloat4x4(&matrices.projection, XMMatrixTranspose(projection));
            
            // Debug: Print matrix info on first render
            static bool printedMatrixInfo = false;
            if (!printedMatrixInfo) {
                XMFLOAT3 pos = gameObject->GetPosition();
                XMFLOAT3 camPos = m_camera->GetPosition();
                
                std::cout << "GameObject position: (" 
                          << pos.x << ", " << pos.y << ", " << pos.z << ")" << std::endl;
                std::cout << "Camera position: (" 
                          << camPos.x << ", " << camPos.y << ", " << camPos.z << ")" << std::endl;
                std::cout << "World matrix translation: (" 
                          << matrices.world._41 << ", " << matrices.world._42 << ", " << matrices.world._43 << ")" << std::endl;
                printedMatrixInfo = true;
            }
            
            // Update constant buffer
            m_matrixBuffer->Update(m_renderer->GetContext(), &matrices);
            m_matrixBuffer->SetVSBuffer(m_renderer->GetContext(), 0);
            
            // Update light buffer
            UpdateLightBuffer();
            m_lightBuffer->SetPSBuffer(m_renderer->GetContext(), 1);
            
            // Render game object
            Profiler::GetInstance().IncrementDrawCalls();
            gameObject->Render(m_renderer->GetContext());
        }

        m_shader->UnsetShader(m_renderer->GetContext());

        // Render particle system
        if (m_particleSystem) {
            XMMATRIX view = m_camera->GetViewMatrix();
            XMMATRIX projection = m_camera->GetProjectionMatrix();
            m_particleSystem->Render(m_renderer->GetContext(), view, projection);
        }
        
        // Render UI
        RenderUI();
        
        Profiler::GetInstance().EndSample("Render");
    }

    bool ExampleGame::InitializeResources() {
        // Create scene
        m_scene = std::make_unique<Scene>();

        // Create camera
        m_camera = std::make_shared<Camera>();
        m_camera->SetPosition(0.0f, 0.0f, -3.0f);  // Closer to see the triangle
        m_camera->SetRotation(0.0f, 0.0f, 0.0f);  // Look straight ahead
        float aspectRatio = static_cast<float>(m_window->GetWidth()) / static_cast<float>(m_window->GetHeight());
        std::cout << "Window size: " << m_window->GetWidth() << "x" << m_window->GetHeight() << std::endl;
        std::cout << "Aspect ratio: " << aspectRatio << std::endl;
        m_camera->SetProjection(XM_PI / 4.0f, aspectRatio, 0.1f, 100.0f);
        m_camera->Update();  // Make sure projection matrix is calculated
        m_scene->SetCamera(m_camera);
        std::cout << "Camera initialized at position (0, 0, -3)" << std::endl;

        // Create shader
        m_shader = std::make_unique<Shader>();

        // Try multiple possible paths for shaders
        std::vector<std::wstring> possiblePaths = {
            L"Engine/Shaders/BasicVertexShader.hlsl",
            L"../Engine/Shaders/BasicVertexShader.hlsl",
            L"../../Engine/Shaders/BasicVertexShader.hlsl",
            L"bin/Engine/Shaders/BasicVertexShader.hlsl"
        };

        std::wstring vertexShaderPath;
        std::wstring pixelShaderPath;
        bool foundShader = false;

        for (const auto& path : possiblePaths) {
            std::ifstream test(path);
            if (test.good()) {
                vertexShaderPath = path;
                pixelShaderPath = path;
                size_t pos = pixelShaderPath.find(L"Vertex");
                if (pos != std::wstring::npos) {
                    pixelShaderPath.replace(pos, 6, L"Pixel");  // "Vertex" is 6 characters
                }
                foundShader = true;
                std::wcout << L"Found shader at: " << vertexShaderPath << std::endl;
                break;
            }
        }

        if (!foundShader) {
            // Use default path
            vertexShaderPath = L"Engine/Shaders/BasicVertexShader.hlsl";
            pixelShaderPath = L"Engine/Shaders/BasicPixelShader.hlsl";
            std::wcout << L"Using default shader path: " << vertexShaderPath << std::endl;
        }

        std::wcout << L"Loading vertex shader: " << vertexShaderPath << std::endl;
        if (!m_shader->LoadVertexShader(m_renderer->GetDevice(), vertexShaderPath)) {
            std::cerr << "Failed to load vertex shader from: ";
            std::wcerr << vertexShaderPath << std::endl;
            return false;
        }
        std::cout << "Vertex shader loaded successfully!" << std::endl;

        std::wcout << L"Loading pixel shader: " << pixelShaderPath << std::endl;
        if (!m_shader->LoadPixelShader(m_renderer->GetDevice(), pixelShaderPath)) {
            std::cerr << "Failed to load pixel shader from: ";
            std::wcerr << pixelShaderPath << std::endl;
            return false;
        }
        std::cout << "Pixel shader loaded successfully!" << std::endl;

        // Create constant buffer for matrices
        m_matrixBuffer = std::make_unique<ConstantBuffer>();
        if (!m_matrixBuffer->Initialize(m_renderer->GetDevice(), sizeof(MatrixBuffer))) {
            std::cerr << "Failed to initialize constant buffer" << std::endl;
            return false;
        }

        // Create constant buffer for lighting
        m_lightBuffer = std::make_unique<ConstantBuffer>();
        if (!m_lightBuffer->Initialize(m_renderer->GetDevice(), sizeof(LightBuffer))) {
            std::cerr << "Failed to initialize light buffer" << std::endl;
            return false;
        }

        // Setup default lighting
        SetupDefaultLighting();

        // Initialize particle system
        m_particleSystem = std::make_unique<ParticleSystem>();
        if (!m_particleSystem->Initialize(m_renderer->GetDevice())) {
            std::cerr << "Failed to initialize particle system" << std::endl;
        } else {
            // Add a test particle emitter
            ParticleEmitter emitter;
            emitter.position = XMFLOAT3(0.0f, 2.0f, 0.0f);
            emitter.velocityMin = XMFLOAT3(-0.5f, 2.0f, -0.5f);
            emitter.velocityMax = XMFLOAT3(0.5f, 4.0f, 0.5f);
            emitter.colorStart = XMFLOAT4(1.0f, 1.0f, 0.0f, 1.0f);
            emitter.colorEnd = XMFLOAT4(1.0f, 0.0f, 0.0f, 0.0f);
            emitter.spawnRate = 20.0f;
            emitter.maxParticles = 500;
            m_particleSystem->AddEmitter(emitter);
            std::cout << "Particle system initialized with test emitter" << std::endl;
        }

        // Initialize physics world
        m_physicsWorld = std::make_unique<PhysicsWorld>();
        m_physicsWorld->Initialize();
        std::cout << "Physics world initialized" << std::endl;

        // Initialize post-processor
        m_postProcessor = std::make_unique<PostProcessor>();
        if (!m_postProcessor->Initialize(m_renderer->GetDevice(), m_window->GetWidth(), m_window->GetHeight())) {
            std::cerr << "Failed to initialize post-processor" << std::endl;
        } else {
            std::cout << "Post-processor initialized" << std::endl;
        }

        // Initialize audio system
        AudioSystem::GetInstance().Initialize();
        std::cout << "Audio system initialized" << std::endl;

        // Setup shader editor
        ShaderEditor::GetInstance().SetShaderPath(
            "Engine/Shaders/BasicVertexShader.hlsl",
            "Engine/Shaders/BasicPixelShader.hlsl"
        );
        ShaderEditor::GetInstance().SetReloadCallback([this]() {
            // Reload shaders
            std::wstring vertexPath = L"Engine/Shaders/BasicVertexShader.hlsl";
            std::wstring pixelPath = L"Engine/Shaders/BasicPixelShader.hlsl";
            m_shader->LoadVertexShader(m_renderer->GetDevice(), vertexPath);
            m_shader->LoadPixelShader(m_renderer->GetDevice(), pixelPath);
        });

        // Try to load Jam.fbx model
        auto& resourceManager = ResourceManager::GetInstance();
        
        std::cout << "Attempting to load Jam.fbx..." << std::endl;
        
        // Try multiple possible paths for the model file
        std::vector<std::string> possibleModelPaths = {
            "Jam.fbx",
            "../Jam.fbx",
            "../../Jam.fbx",
            "../../../Jam.fbx",
            "../../../../Jam.fbx",
            "bin/Jam.fbx",
            "../bin/Jam.fbx"
        };
        
        std::shared_ptr<Model> model = nullptr;
        std::string loadedPath;
        
        for (const auto& path : possibleModelPaths) {
            std::ifstream test(path);
            if (test.good()) {
                std::cout << "Found model file at: " << path << std::endl;
                model = resourceManager.LoadModel(m_renderer->GetDevice(), path);
                if (model) {
                    loadedPath = path;
                    break;
                }
            }
        }
        
        if (!model) {
            // Try absolute path based on executable location
            std::filesystem::path exePath = std::filesystem::current_path();
            std::filesystem::path projectRoot = exePath;
            
            // Try to find project root by going up directories
            for (int i = 0; i < 5; ++i) {
                std::filesystem::path testPath = projectRoot / "Jam.fbx";
                if (std::filesystem::exists(testPath)) {
                    std::cout << "Found model file at: " << testPath.string() << std::endl;
                    model = resourceManager.LoadModel(m_renderer->GetDevice(), testPath.string());
                    if (model) {
                        loadedPath = testPath.string();
                        break;
                    }
                }
                projectRoot = projectRoot.parent_path();
            }
        }
        
        if (model) {
            std::cout << "Successfully loaded Jam.fbx from: " << loadedPath << std::endl;
            auto gameObject = std::make_shared<GameObject>("Jam");
            gameObject->SetModel(model);
            gameObject->SetPosition(0.0f, 0.0f, 0.0f);
            // Rotate model to fix orientation (rotate around X-axis by 90 degrees to fix head pointing down)
            // Set initial Y-axis rotation to 360 degrees
            gameObject->SetRotation(XM_PI / 2.0f, 2.0f * XM_PI, 0.0f);  // 90 degrees X-axis + 360 degrees Y-axis
            gameObject->SetScale(1.0f, 1.0f, 1.0f);
            m_scene->AddGameObject(gameObject);
            std::cout << "Added Jam model to scene with 360 degree initial rotation" << std::endl;
        } else {
            std::cerr << "Failed to load Jam.fbx from any path, creating fallback triangle..." << std::endl;
            
            // Fallback: Create a simple triangle - make it bigger and ensure it's visible
            // Triangle facing the camera (normal points towards -Z, which is camera direction)
            std::vector<Vertex> vertices = {
                { XMFLOAT3(-2.0f, -2.0f, 0.0f), XMFLOAT2(0.0f, 1.0f), XMFLOAT3(0.0f, 0.0f, 1.0f) },  // Bottom left
                { XMFLOAT3(0.0f, 2.0f, 0.0f), XMFLOAT2(0.5f, 0.0f), XMFLOAT3(0.0f, 0.0f, 1.0f) },    // Top center
                { XMFLOAT3(2.0f, -2.0f, 0.0f), XMFLOAT2(1.0f, 1.0f), XMFLOAT3(0.0f, 0.0f, 1.0f) }   // Bottom right
            };

            std::vector<unsigned int> indices = { 0, 1, 2 };

            auto mesh = std::make_unique<Mesh>();
            if (!mesh->Initialize(m_renderer->GetDevice(), vertices, indices)) {
                std::cerr << "Failed to initialize fallback mesh" << std::endl;
                return false;
            }

            // Create a model and add the mesh to it
            auto fallbackModel = std::make_shared<Model>();
            fallbackModel->AddMesh(std::move(mesh));

            // Create a game object with the model
            auto gameObject = std::make_shared<GameObject>("Triangle");
            gameObject->SetModel(fallbackModel);
            gameObject->SetPosition(0.0f, 0.0f, 0.0f);
            gameObject->SetScale(1.0f, 1.0f, 1.0f);

            // Add to scene
            m_scene->AddGameObject(gameObject);
            std::cout << "Added fallback triangle to scene" << std::endl;
        }

        // Create ground plane
        CreateGroundPlane();

        std::cout << "Example Game initialized. Use WASD to move camera, Q/E to move up/down, Mouse drag to rotate." << std::endl;
        std::cout << "Scene has " << m_scene->GetGameObjects().size() << " game objects" << std::endl;

        return true;
    }

    void ExampleGame::CreateGroundPlane() {
        // Create a large ground plane (rectangle) below the model
        // Size: 20x20 units, positioned at y = -1 (slightly below model)
        float groundSize = 20.0f;
        float groundY = -1.0f;  // Position below the model
        
        std::vector<Vertex> groundVertices = {
            // Top-left
            { XMFLOAT3(-groundSize / 2.0f, groundY, -groundSize / 2.0f), 
              XMFLOAT2(0.0f, 0.0f), 
              XMFLOAT3(0.0f, 1.0f, 0.0f) },  // Normal pointing up
            // Top-right
            { XMFLOAT3(groundSize / 2.0f, groundY, -groundSize / 2.0f), 
              XMFLOAT2(1.0f, 0.0f), 
              XMFLOAT3(0.0f, 1.0f, 0.0f) },
            // Bottom-left
            { XMFLOAT3(-groundSize / 2.0f, groundY, groundSize / 2.0f), 
              XMFLOAT2(0.0f, 1.0f), 
              XMFLOAT3(0.0f, 1.0f, 0.0f) },
            // Bottom-right
            { XMFLOAT3(groundSize / 2.0f, groundY, groundSize / 2.0f), 
              XMFLOAT2(1.0f, 1.0f), 
              XMFLOAT3(0.0f, 1.0f, 0.0f) }
        };

        // Two triangles to form a rectangle
        std::vector<unsigned int> groundIndices = {
            0, 1, 2,  // First triangle
            1, 3, 2   // Second triangle
        };

        auto groundMesh = std::make_unique<Mesh>();
        if (!groundMesh->Initialize(m_renderer->GetDevice(), groundVertices, groundIndices)) {
            std::cerr << "Failed to initialize ground plane mesh" << std::endl;
            return;
        }

        // Create a model for the ground
        auto groundModel = std::make_shared<Model>();
        groundModel->AddMesh(std::move(groundMesh));
        
        // Create a gray texture for the ground
        auto groundTexture = std::make_shared<Texture>();
        if (groundTexture->CreateDefault(m_renderer->GetDevice(), 0xFF808080)) {  // Gray color (0x80 = 128/255)
            groundModel->SetTexture(groundTexture);
        }

        // Create a game object for the ground
        auto groundObject = std::make_shared<GameObject>("Ground");
        groundObject->SetModel(groundModel);
        groundObject->SetPosition(0.0f, 0.0f, 0.0f);
        groundObject->SetRotation(0.0f, 0.0f, 0.0f);
        groundObject->SetScale(1.0f, 1.0f, 1.0f);

        // Add to scene
        m_scene->AddGameObject(groundObject);
        std::cout << "Created ground plane (20x20 units)" << std::endl;
    }

    void ExampleGame::SetupDefaultLighting() {
        auto& lightManager = LightManager::GetInstance();
        lightManager.ClearLights();

        // Add a directional light (sun)
        Light dirLight;
        dirLight.type = LightType::Directional;
        dirLight.direction = XMFLOAT3(0.5f, -1.0f, 0.3f);
        dirLight.color = XMFLOAT3(1.0f, 1.0f, 0.95f);  // Slightly warm white
        dirLight.intensity = 1.2f;
        dirLight.enabled = true;
        lightManager.AddLight(dirLight);

        // Add a point light
        Light pointLight;
        pointLight.type = LightType::Point;
        pointLight.position = XMFLOAT3(2.0f, 3.0f, 2.0f);
        pointLight.color = XMFLOAT3(1.0f, 0.8f, 0.6f);  // Warm light
        pointLight.intensity = 1.5f;
        pointLight.range = 10.0f;
        pointLight.enabled = true;
        lightManager.AddLight(pointLight);

        std::cout << "Setup default lighting (1 directional + 1 point light)" << std::endl;
    }

    void ExampleGame::UpdateLightBuffer() {
        auto& lightManager = LightManager::GetInstance();
        const auto& lights = lightManager.GetLights();

        LightBuffer lightBuffer = {};
        
        // Set ambient color
        lightBuffer.ambientColor = XMFLOAT3(0.2f, 0.2f, 0.25f);  // Slightly blue ambient
        
        // Copy lights to buffer
        size_t lightCount = (lights.size() < static_cast<size_t>(LightManager::MAX_LIGHTS)) 
            ? lights.size() 
            : static_cast<size_t>(LightManager::MAX_LIGHTS);
        lightBuffer.lightCount = static_cast<int>(lightCount);

        for (size_t i = 0; i < lightCount; ++i) {
            const auto& light = lights[i];
            if (!light.enabled) {
                continue;
            }

            LightData& lightData = lightBuffer.lights[i];
            lightData.position = light.position;
            lightData.direction = light.direction;
            lightData.color = light.color;
            lightData.intensity = light.intensity;
            
            // Pack properties
            lightData.properties.x = static_cast<float>(static_cast<int>(light.type));
            lightData.properties.y = light.range;
            lightData.properties.z = light.innerConeAngle;
            lightData.properties.w = light.outerConeAngle;
        }

        // Update constant buffer
        m_lightBuffer->Update(m_renderer->GetContext(), &lightBuffer);
    }

    void ExampleGame::RenderUI() {
#ifdef IMGUI_ENABLED
        // Create docking space (Unity-style) - if available
        #ifdef IMGUI_HAS_DOCK
        ImGuiWindowFlags window_flags = ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoDocking;
        ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->Pos);
        ImGui::SetNextWindowSize(viewport->Size);
        ImGui::SetNextWindowViewport(viewport->ID);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        window_flags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove;
        window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;
        
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        ImGui::Begin("DockSpace", nullptr, window_flags);
        ImGui::PopStyleVar();
        ImGui::PopStyleVar(2);
        
        // DockSpace
        ImGuiIO& io = ImGui::GetIO();
        if (io.ConfigFlags & ImGuiConfigFlags_DockingEnable) {
            ImGuiID dockspace_id = ImGui::GetID("MyDockSpace");
            ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_PassthruCentralNode);
        }
        #endif
        
        // Main menu bar
        if (ImGui::BeginMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                if (ImGui::MenuItem("Import Model...", "Drag & Drop")) {
                    // Handled by drag and drop
                }
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("View")) {
                ImGui::MenuItem("Model Properties", nullptr, &m_showModelProperties);
                ImGui::MenuItem("Lighting", nullptr, &m_showLightingPanel);
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }

        // Model Properties Panel
        if (m_showModelProperties) {
            ImGui::Begin("Model Properties", &m_showModelProperties);
            
            // List of game objects
            ImGui::Text("Scene Objects:");
            auto& gameObjects = m_scene->GetGameObjects();
            
            for (size_t i = 0; i < gameObjects.size(); ++i) {
                auto& obj = gameObjects[i];
                bool isSelected = (m_selectedObject == obj);
                
                if (ImGui::Selectable(obj->GetName().c_str(), isSelected)) {
                    m_selectedObject = obj;
                }
            }
            
            ImGui::Separator();
            
            // Selected object properties (Unity-style Transform)
            if (m_selectedObject) {
                ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.2f, 0.4f, 0.6f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0.3f, 0.5f, 0.7f, 1.0f));
                
                if (ImGui::CollapsingHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen)) {
                    // Position
                    XMFLOAT3 pos = m_selectedObject->GetPosition();
                    float posArray[3] = { pos.x, pos.y, pos.z };
                    ImGui::PushID("Position");
                    if (ImGui::DragFloat3("Position", posArray, 0.1f)) {
                        m_selectedObject->SetPosition(posArray[0], posArray[1], posArray[2]);
                    }
                    ImGui::PopID();
                    
                    // Rotation (in degrees, Unity-style)
                    XMFLOAT3 rot = m_selectedObject->GetRotation();
                    float rotDeg[3] = { 
                        rot.x * 180.0f / XM_PI, 
                        rot.y * 180.0f / XM_PI, 
                        rot.z * 180.0f / XM_PI 
                    };
                    ImGui::PushID("Rotation");
                    if (ImGui::DragFloat3("Rotation", rotDeg, 1.0f, -360.0f, 360.0f)) {
                        // Normalize to -180 to 180 range
                        for (int i = 0; i < 3; ++i) {
                            while (rotDeg[i] > 180.0f) rotDeg[i] -= 360.0f;
                            while (rotDeg[i] < -180.0f) rotDeg[i] += 360.0f;
                        }
                        m_selectedObject->SetRotation(
                            rotDeg[0] * XM_PI / 180.0f,
                            rotDeg[1] * XM_PI / 180.0f,
                            rotDeg[2] * XM_PI / 180.0f
                        );
                    }
                    ImGui::PopID();
                    
                    // Scale
                    XMFLOAT3 scale = m_selectedObject->GetScale();
                    float scaleArray[3] = { scale.x, scale.y, scale.z };
                    ImGui::PushID("Scale");
                    if (ImGui::DragFloat3("Scale", scaleArray, 0.01f, 0.01f, 10.0f)) {
                        m_selectedObject->SetScale(scaleArray[0], scaleArray[1], scaleArray[2]);
                    }
                    ImGui::PopID();
                    
                    // Uniform scale toggle
                    ImGui::Separator();
                    float uniformScale = (scale.x + scale.y + scale.z) / 3.0f;
                    if (ImGui::DragFloat("Uniform Scale", &uniformScale, 0.01f, 0.01f, 10.0f)) {
                        m_selectedObject->SetScale(uniformScale);
                    }
                    
                    // Manipulation mode indicator
                    ImGui::Separator();
                    ImGui::Text("Manipulation:");
                    if (m_isRotatingObject) {
                        ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "Rotating (Alt+R + Mouse Drag)");
                    } else if (m_isTranslatingObject) {
                        ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "Translating (Alt+T + Mouse Drag)");
                    } else if (m_isScalingObject) {
                        ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "Scaling (Alt+S + Mouse Drag)");
                    } else {
                        ImGui::Text("Ready");
                    }
                    
                    ImGui::TextWrapped("Controls:");
                    ImGui::BulletText("Alt + Mouse Drag: Rotate");
                    ImGui::BulletText("Alt + R + Mouse Drag: Rotate");
                    ImGui::BulletText("Alt + T + Mouse Drag: Translate");
                    ImGui::BulletText("Alt + S + Mouse Drag: Scale");
                }
                
                ImGui::PopStyleColor(2);
                
                // Object name
                ImGui::Separator();
                ImGui::Text("Name: %s", m_selectedObject->GetName().c_str());
                
                // Delete button
                if (ImGui::Button("Delete Object")) {
                    // Remove from scene (we'll need to add this functionality)
                    m_selectedObject = nullptr;
                }
            } else {
                ImGui::Text("No object selected");
            }
            
            ImGui::End();
        }
        
        // Lighting Panel
        if (m_showLightingPanel) {
            ImGui::Begin("Lighting", &m_showLightingPanel);
            
            auto& lightManager = LightManager::GetInstance();
            auto& lights = lightManager.GetLights();
            
            ImGui::Text("Lights (%zu/%d):", lights.size(), LightManager::MAX_LIGHTS);
            
            for (size_t i = 0; i < lights.size(); ++i) {
                auto& light = lights[i];
                char label[64];
                snprintf(label, sizeof(label), "Light %zu", i + 1);
                
                if (ImGui::TreeNode(label)) {
                    ImGui::Checkbox("Enabled", &light.enabled);
                    
                    const char* lightTypes[] = { "Directional", "Point", "Spot" };
                    int currentType = static_cast<int>(light.type);
                    if (ImGui::Combo("Type", &currentType, lightTypes, 3)) {
                        light.type = static_cast<LightType>(currentType);
                    }
                    
                    if (light.type == LightType::Point || light.type == LightType::Spot) {
                        float pos[3] = { light.position.x, light.position.y, light.position.z };
                        if (ImGui::DragFloat3("Position", pos, 0.1f)) {
                            light.position = XMFLOAT3(pos[0], pos[1], pos[2]);
                        }
                    }
                    
                    if (light.type == LightType::Directional || light.type == LightType::Spot) {
                        float dir[3] = { light.direction.x, light.direction.y, light.direction.z };
                        if (ImGui::DragFloat3("Direction", dir, 0.01f)) {
                            XMVECTOR dirVec = XMVector3Normalize(XMVectorSet(dir[0], dir[1], dir[2], 0.0f));
                            XMStoreFloat3(&light.direction, dirVec);
                        }
                    }
                    
                    float color[3] = { light.color.x, light.color.y, light.color.z };
                    if (ImGui::ColorEdit3("Color", color)) {
                        light.color = XMFLOAT3(color[0], color[1], color[2]);
                    }
                    
                    ImGui::DragFloat("Intensity", &light.intensity, 0.1f, 0.0f, 10.0f);
                    
                    if (light.type == LightType::Point || light.type == LightType::Spot) {
                        ImGui::DragFloat("Range", &light.range, 0.5f, 0.1f, 100.0f);
                    }
                    
                    if (light.type == LightType::Spot) {
                        ImGui::DragFloat("Inner Cone", &light.innerConeAngle, 1.0f, 0.0f, 90.0f);
                        ImGui::DragFloat("Outer Cone", &light.outerConeAngle, 1.0f, 0.0f, 90.0f);
                    }
                    
                    if (ImGui::Button("Remove")) {
                        lightManager.RemoveLight(i);
                        ImGui::TreePop();
                        break;
                    }
                    
                    ImGui::TreePop();
                }
            }
            
            if (lights.size() < LightManager::MAX_LIGHTS) {
                if (ImGui::Button("Add Light")) {
                    Light newLight;
                    newLight.type = LightType::Point;
                    newLight.position = XMFLOAT3(0.0f, 5.0f, 0.0f);
                    newLight.color = XMFLOAT3(1.0f, 1.0f, 1.0f);
                    newLight.intensity = 1.0f;
                    newLight.range = 10.0f;
                    newLight.enabled = true;
                    lightManager.AddLight(newLight);
                }
            }
            
            ImGui::End();
        }

        // Particle System Panel
        if (m_showParticlePanel && m_particleSystem) {
            ImGui::Begin("Particle System", &m_showParticlePanel);
            
            size_t emitterCount = m_particleSystem->GetEmitterCount();
            ImGui::Text("Emitters: %zu", emitterCount);
            ImGui::Text("Active Particles: %zu", m_particleSystem->GetActiveParticleCount());
            
            for (size_t i = 0; i < emitterCount; ++i) {
                auto& emitter = m_particleSystem->GetEmitter(i);
                char label[64];
                snprintf(label, sizeof(label), "Emitter %zu", i + 1);
                
                if (ImGui::TreeNode(label)) {
                    ImGui::Checkbox("Enabled", &emitter.enabled);
                    float pos[3] = { emitter.position.x, emitter.position.y, emitter.position.z };
                    if (ImGui::DragFloat3("Position", pos, 0.1f)) {
                        emitter.position = XMFLOAT3(pos[0], pos[1], pos[2]);
                    }
                    ImGui::DragFloat("Spawn Rate", &emitter.spawnRate, 1.0f, 0.1f, 100.0f);
                    ImGui::DragInt("Max Particles", &emitter.maxParticles, 10, 0, 10000);
                    ImGui::TreePop();
                }
            }
            
            if (ImGui::Button("Add Emitter")) {
                ParticleEmitter newEmitter;
                newEmitter.position = XMFLOAT3(0.0f, 2.0f, 0.0f);
                m_particleSystem->AddEmitter(newEmitter);
            }
            
            ImGui::End();
        }

        // Physics Panel
        if (m_showPhysicsPanel && m_physicsWorld) {
            ImGui::Begin("Physics", &m_showPhysicsPanel);
            
            float gravity[3] = { m_physicsWorld->GetGravity().x, m_physicsWorld->GetGravity().y, m_physicsWorld->GetGravity().z };
            if (ImGui::DragFloat3("Gravity", gravity, 0.1f)) {
                m_physicsWorld->SetGravity(XMFLOAT3(gravity[0], gravity[1], gravity[2]));
            }
            
            auto collisions = m_physicsWorld->GetCollisions();
            ImGui::Text("Collisions: %zu", collisions.size());
            
            if (ImGui::Button("Add Physics Body")) {
                if (m_selectedObject) {
                    PhysicsBody body;
                    body.mass = 1.0f;
                    body.isStatic = false;
                    m_physicsWorld->AddBody(m_selectedObject, body);
                }
            }
            
            ImGui::End();
        }

        // Post-Processing Panel
        if (m_showPostProcessPanel && m_postProcessor) {
            ImGui::Begin("Post-Processing", &m_showPostProcessPanel);
            
            bool bloom = m_postProcessor->IsEffectEnabled(PostProcessEffect::Bloom);
            if (ImGui::Checkbox("Bloom", &bloom)) {
                m_postProcessor->EnableEffect(PostProcessEffect::Bloom, bloom);
            }
            
            if (bloom) {
                float intensity = 1.0f;
                ImGui::DragFloat("Bloom Intensity", &intensity, 0.1f, 0.0f, 5.0f);
                m_postProcessor->SetBloomIntensity(intensity);
            }
            
            bool ssao = m_postProcessor->IsEffectEnabled(PostProcessEffect::SSAO);
            if (ImGui::Checkbox("SSAO", &ssao)) {
                m_postProcessor->EnableEffect(PostProcessEffect::SSAO, ssao);
            }
            
            ImGui::End();
        }

        // Shader Editor Panel
        if (m_showShaderEditor) {
            ImGui::Begin("Shader Editor", &m_showShaderEditor);
            
            ImGui::Text("Real-time shader editing enabled");
            ImGui::Text("Edit shader files and they will auto-reload");
            ImGui::Separator();
            ImGui::Text("Vertex Shader: Engine/Shaders/BasicVertexShader.hlsl");
            ImGui::Text("Pixel Shader: Engine/Shaders/BasicPixelShader.hlsl");
            
            if (ImGui::Button("Reload Shaders")) {
                ShaderEditor::GetInstance().ReloadShaders();
            }
            
            ImGui::End();
        }

        // Performance Stats
        ImGui::Begin("Performance");
        auto& profiler = Profiler::GetInstance();
        ImGui::Text("FPS: %.1f", profiler.GetFPS());
        ImGui::Text("Frame Time: %.2f ms", profiler.GetFrameTime());
        ImGui::Text("Draw Calls: %zu", profiler.GetDrawCalls());
        ImGui::Separator();
        ImGui::Text("Profiler Samples:");
        const auto& samples = profiler.GetAllSamples();
        for (const auto& sample : samples) {
            ImGui::Text("%s: %.3f ms", sample.first.c_str(), sample.second);
        }
        ImGui::End();

        // Help window
        ImGui::Begin("Help");
        ImGui::Text("Controls:");
        ImGui::BulletText("WASD: Move camera");
        ImGui::BulletText("Q/E: Move camera up/down");
        ImGui::BulletText("Mouse drag: Rotate camera");
        ImGui::BulletText("Drag & Drop: Import 3D models");
        ImGui::Separator();
        ImGui::Text("Select an object in Model Properties");
        ImGui::Text("to edit its position, rotation, and scale.");
        ImGui::Separator();
        ImGui::Text("Use Lighting panel to add and configure");
        ImGui::Text("directional, point, and spot lights.");
        ImGui::End();
        
        // Handle drag and drop
        HandleDragDrop();
        
        // End docking space - if used
        #ifdef IMGUI_HAS_DOCK
        ImGui::End();
        #endif
#endif
    }

    void ExampleGame::HandleDragDrop() {
        auto droppedFiles = m_window->GetDroppedFiles();
        if (droppedFiles.empty()) {
            return;
        }

        auto& resourceManager = ResourceManager::GetInstance();
        
        for (const auto& filePath : droppedFiles) {
            // Check if it's a model file
            std::filesystem::path path(filePath);
            std::wstring ext = path.extension().wstring();
            
            // Convert to lowercase for comparison
            std::transform(ext.begin(), ext.end(), ext.begin(), ::towlower);
            
            if (ext == L".fbx" || ext == L".obj" || ext == L".dae" || ext == L".3ds" || ext == L".blend") {
                // Convert wide string to string
                std::string filePathStr;
                int size_needed = WideCharToMultiByte(CP_UTF8, 0, filePath.c_str(), -1, NULL, 0, NULL, NULL);
                filePathStr.resize(size_needed);
                WideCharToMultiByte(CP_UTF8, 0, filePath.c_str(), -1, &filePathStr[0], size_needed, NULL, NULL);
                filePathStr.resize(size_needed - 1);  // Remove null terminator
                
                std::cout << "Loading dropped model: " << filePathStr << std::endl;
                
                auto model = resourceManager.LoadModel(m_renderer->GetDevice(), filePathStr);
                if (model) {
                    auto gameObject = std::make_shared<GameObject>(path.stem().string());
                    gameObject->SetModel(model);
                    gameObject->SetPosition(0.0f, 0.0f, 0.0f);
                    gameObject->SetRotation(0.0f, 0.0f, 0.0f);
                    gameObject->SetScale(1.0f, 1.0f, 1.0f);
                    m_scene->AddGameObject(gameObject);
                    m_selectedObject = gameObject;  // Select the newly loaded object
                    std::cout << "Successfully loaded: " << filePathStr << std::endl;
                } else {
                    std::cerr << "Failed to load: " << filePathStr << std::endl;
                }
            }
        }
        
        // Clear dropped files
        m_window->ClearDroppedFiles();
    }
}

