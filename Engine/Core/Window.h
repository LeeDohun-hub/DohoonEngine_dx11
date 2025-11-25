#pragma once

#include <Windows.h>
#include <string>
#include <vector>

namespace Engine {
    class Window {
    public:
        Window();
        ~Window();

        bool Initialize(const std::wstring& title, int width, int height);
        void Shutdown();
        bool ProcessMessages();
        void Present();

        HWND GetHandle() const { return m_hWnd; }
        int GetWidth() const { return m_width; }
        int GetHeight() const { return m_height; }
        bool IsFullscreen() const { return m_isFullscreen; }

        void SetFullscreen(bool fullscreen);
        
        // Drag and drop support
        void EnableDragDrop(bool enable = true);
        std::vector<std::wstring> GetDroppedFiles() const { return m_droppedFiles; }
        void ClearDroppedFiles() { m_droppedFiles.clear(); }

    private:
        static LRESULT CALLBACK WindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

        HWND m_hWnd;
        HINSTANCE m_hInstance;
        std::wstring m_title;
        int m_width;
        int m_height;
        bool m_isFullscreen;
        bool m_isRunning;
        std::vector<std::wstring> m_droppedFiles;  // For drag and drop
    };
}

