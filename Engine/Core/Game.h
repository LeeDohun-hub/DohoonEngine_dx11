#pragma once

#include "Window.h"
#include "Renderer.h"
#include "Input.h"
#include <memory>

namespace Engine {
    class Game {
    public:
        Game();
        virtual ~Game();

        virtual bool Initialize(const std::wstring& title, int width, int height);
        void Run();
        void Shutdown();

        virtual void Update(float deltaTime) = 0;
        virtual void Render() = 0;

    protected:
        std::unique_ptr<Window> m_window;
        std::unique_ptr<Renderer> m_renderer;
        Input* m_input;

    private:
        void GameLoop();
        float CalculateDeltaTime();

        bool m_isRunning;
        LARGE_INTEGER m_frequency;
        LARGE_INTEGER m_lastTime;
    };
}

