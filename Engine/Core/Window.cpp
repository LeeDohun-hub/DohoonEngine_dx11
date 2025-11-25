#include "Window.h"
#include <iostream>
#include <shellapi.h>  // For drag and drop

namespace Engine {
    Window::Window()
        : m_hWnd(nullptr)
        , m_hInstance(nullptr)
        , m_width(1280)
        , m_height(720)
        , m_isFullscreen(false)
        , m_isRunning(true)
    {
    }

    Window::~Window() {
        Shutdown();
    }

    bool Window::Initialize(const std::wstring& title, int width, int height) {
        m_title = title;
        m_width = width;
        m_height = height;
        m_hInstance = GetModuleHandle(nullptr);

        WNDCLASSEXW wc = {};
        wc.cbSize = sizeof(WNDCLASSEXW);
        wc.style = CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = m_hInstance;
        wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(IDC_ARROW));
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        wc.lpszClassName = L"DirectX11EngineWindow";
        wc.hIcon = LoadIconW(nullptr, MAKEINTRESOURCEW(IDI_APPLICATION));
        wc.hIconSm = LoadIconW(nullptr, MAKEINTRESOURCEW(IDI_APPLICATION));

        if (!RegisterClassExW(&wc)) {
            std::wcerr << L"Failed to register window class" << std::endl;
            return false;
        }

        RECT rect = { 0, 0, m_width, m_height };
        AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);

        m_hWnd = CreateWindowExW(
            0,
            L"DirectX11EngineWindow",
            m_title.c_str(),
            WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            rect.right - rect.left,
            rect.bottom - rect.top,
            nullptr,
            nullptr,
            m_hInstance,
            this
        );

        if (!m_hWnd) {
            std::wcerr << L"Failed to create window" << std::endl;
            return false;
        }

        SetWindowLongPtr(m_hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));

        // Enable drag and drop
        EnableDragDrop(true);

        ShowWindow(m_hWnd, SW_SHOW);
        UpdateWindow(m_hWnd);

        return true;
    }
    
    void Window::EnableDragDrop(bool enable) {
        if (m_hWnd) {
            DragAcceptFiles(m_hWnd, enable ? TRUE : FALSE);
        }
    }

    void Window::Shutdown() {
        if (m_hWnd) {
            DestroyWindow(m_hWnd);
            m_hWnd = nullptr;
        }
    }

    bool Window::ProcessMessages() {
        MSG msg = {};
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                m_isRunning = false;
                return false;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        return m_isRunning;
    }

    void Window::Present() {
        // Present is handled by the renderer
    }

    void Window::SetFullscreen(bool fullscreen) {
        m_isFullscreen = fullscreen;
        // TODO: Implement fullscreen toggle
    }

    LRESULT CALLBACK Window::WindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
        Window* pWindow = reinterpret_cast<Window*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));

        switch (message) {
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        case WM_SIZE:
            if (pWindow) {
                pWindow->m_width = LOWORD(lParam);
                pWindow->m_height = HIWORD(lParam);
            }
            return 0;

        case WM_DROPFILES:
            if (pWindow) {
                HDROP hDrop = reinterpret_cast<HDROP>(wParam);
                UINT fileCount = DragQueryFileW(hDrop, 0xFFFFFFFF, nullptr, 0);
                
                pWindow->m_droppedFiles.clear();
                for (UINT i = 0; i < fileCount; ++i) {
                    UINT bufferSize = DragQueryFileW(hDrop, i, nullptr, 0) + 1;
                    std::wstring filePath(bufferSize, L'\0');
                    DragQueryFileW(hDrop, i, &filePath[0], bufferSize);
                    filePath.resize(bufferSize - 1);  // Remove null terminator
                    pWindow->m_droppedFiles.push_back(filePath);
                }
                DragFinish(hDrop);
            }
            return 0;

        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
}

