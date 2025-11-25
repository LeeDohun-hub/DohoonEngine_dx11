#include "Input.h"

namespace Engine {
    Input& Input::GetInstance() {
        static Input instance;
        return instance;
    }

    Input::Input()
        : m_mouseX(0)
        , m_mouseY(0)
        , m_mouseDeltaX(0)
        , m_mouseDeltaY(0)
    {
        for (int i = 0; i < 3; ++i) {
            m_currentMouseButtons[i] = false;
            m_previousMouseButtons[i] = false;
        }
    }

    void Input::Update() {
        m_previousKeys = m_currentKeys;
        for (int i = 0; i < 3; ++i) {
            m_previousMouseButtons[i] = m_currentMouseButtons[i];
        }

        m_mouseDeltaX = 0;
        m_mouseDeltaY = 0;

        POINT cursorPos;
        if (GetCursorPos(&cursorPos)) {
            m_mouseDeltaX = cursorPos.x - m_mouseX;
            m_mouseDeltaY = cursorPos.y - m_mouseY;
            m_mouseX = cursorPos.x;
            m_mouseY = cursorPos.y;
        }

        // Update keyboard state
        for (int i = 0; i < 256; ++i) {
            m_currentKeys[i] = (GetAsyncKeyState(i) & 0x8000) != 0;
        }

        // Update mouse state
        m_currentMouseButtons[0] = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
        m_currentMouseButtons[1] = (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;
        m_currentMouseButtons[2] = (GetAsyncKeyState(VK_MBUTTON) & 0x8000) != 0;
    }

    bool Input::IsKeyDown(int keyCode) const {
        auto it = m_currentKeys.find(keyCode);
        return it != m_currentKeys.end() && it->second;
    }

    bool Input::IsKeyPressed(int keyCode) const {
        bool current = IsKeyDown(keyCode);
        auto it = m_previousKeys.find(keyCode);
        bool previous = it != m_previousKeys.end() && it->second;
        return current && !previous;
    }

    bool Input::IsKeyReleased(int keyCode) const {
        bool current = IsKeyDown(keyCode);
        auto it = m_previousKeys.find(keyCode);
        bool previous = it != m_previousKeys.end() && it->second;
        return !current && previous;
    }

    bool Input::IsMouseButtonDown(int button) const {
        if (button < 0 || button >= 3) return false;
        return m_currentMouseButtons[button];
    }

    bool Input::IsMouseButtonPressed(int button) const {
        if (button < 0 || button >= 3) return false;
        return m_currentMouseButtons[button] && !m_previousMouseButtons[button];
    }

    void Input::GetMousePosition(int& x, int& y) const {
        x = m_mouseX;
        y = m_mouseY;
    }

    void Input::GetMouseDelta(int& dx, int& dy) const {
        dx = m_mouseDeltaX;
        dy = m_mouseDeltaY;
    }
}

