#include "Game.h"
#include <iostream>

namespace Engine {
    Game::Game()
        : m_isRunning(false)
        , m_input(&Input::GetInstance())
    {
        QueryPerformanceFrequency(&m_frequency);
        QueryPerformanceCounter(&m_lastTime);
    }

    Game::~Game() {
        Shutdown();
    }

    bool Game::Initialize(const std::wstring& title, int width, int height) {
        m_window = std::make_unique<Window>();
        if (!m_window->Initialize(title, width, height)) {
            std::cerr << "Failed to initialize window" << std::endl;
            return false;
        }

        m_renderer = std::make_unique<Renderer>();
        if (!m_renderer->Initialize(m_window.get())) {
            std::cerr << "Failed to initialize renderer" << std::endl;
            return false;
        }

        m_isRunning = true;
        return true;
    }

    void Game::Run() {
        if (!m_isRunning) {
            std::cerr << "Game not initialized" << std::endl;
            return;
        }

        GameLoop();
    }

    void Game::Shutdown() {
        if (m_renderer) {
            m_renderer->Shutdown();
            m_renderer.reset();
        }

        if (m_window) {
            m_window->Shutdown();
            m_window.reset();
        }

        m_isRunning = false;
    }

    void Game::GameLoop() {
        while (m_isRunning) {
            if (!m_window->ProcessMessages()) {
                m_isRunning = false;
                break;
            }

            float deltaTime = CalculateDeltaTime();
            m_input->Update();

            Update(deltaTime);

            m_renderer->BeginFrame();
            Render();
            m_renderer->EndFrame();
        }
    }

    float Game::CalculateDeltaTime() {
        LARGE_INTEGER currentTime;
        QueryPerformanceCounter(&currentTime);

        float deltaTime = static_cast<float>(currentTime.QuadPart - m_lastTime.QuadPart) / static_cast<float>(m_frequency.QuadPart);
        m_lastTime = currentTime;

        return deltaTime;
    }
}

