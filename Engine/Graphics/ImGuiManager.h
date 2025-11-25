#pragma once

#ifdef IMGUI_ENABLED
#include <d3d11.h>
#include <imgui.h>
#include <imgui_impl_win32.h>
#include <imgui_impl_dx11.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

namespace Engine {
    class Window;
    
    class ImGuiManager {
    public:
        static ImGuiManager& GetInstance();
        
        bool Initialize(ID3D11Device* device, ID3D11DeviceContext* context, HWND hWnd);
        void Shutdown();
        void BeginFrame();
        void EndFrame();
        void Render();
        void SetupUnityStyle();
        
    private:
        ImGuiManager() = default;
        ~ImGuiManager() = default;
        ImGuiManager(const ImGuiManager&) = delete;
        ImGuiManager& operator=(const ImGuiManager&) = delete;
        
        bool m_initialized = false;
    };
}
#else
namespace Engine {
    class ImGuiManager {
    public:
        static ImGuiManager& GetInstance() { static ImGuiManager instance; return instance; }
        bool Initialize(void*, void*, void*) { return false; }
        void Shutdown() {}
        void BeginFrame() {}
        void EndFrame() {}
        void Render() {}
    };
}
#endif

