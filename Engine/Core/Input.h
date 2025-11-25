#pragma once

#include <Windows.h>
#include <unordered_map>

namespace Engine {
    class Input {
    public:
        static Input& GetInstance();

        void Update();
        bool IsKeyDown(int keyCode) const;
        bool IsKeyPressed(int keyCode) const;
        bool IsKeyReleased(int keyCode) const;
        bool IsMouseButtonDown(int button) const;
        bool IsMouseButtonPressed(int button) const;
        void GetMousePosition(int& x, int& y) const;
        void GetMouseDelta(int& dx, int& dy) const;

    private:
        Input();
        ~Input() = default;
        Input(const Input&) = delete;
        Input& operator=(const Input&) = delete;

        std::unordered_map<int, bool> m_currentKeys;
        std::unordered_map<int, bool> m_previousKeys;
        bool m_currentMouseButtons[3];
        bool m_previousMouseButtons[3];
        int m_mouseX;
        int m_mouseY;
        int m_mouseDeltaX;
        int m_mouseDeltaY;
    };
}

