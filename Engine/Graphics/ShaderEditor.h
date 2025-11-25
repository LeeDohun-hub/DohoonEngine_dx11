#pragma once

#include <string>
#include <memory>
#include <functional>

namespace Engine {
    class ShaderEditor {
    public:
        static ShaderEditor& GetInstance();

        void SetShaderPath(const std::string& vertexPath, const std::string& pixelPath);
        void SetReloadCallback(std::function<void()> callback);
        void CheckForChanges();  // Call this periodically to check if shader files changed
        void ReloadShaders();

        bool IsEnabled() const { return m_enabled; }
        void SetEnabled(bool enabled) { m_enabled = enabled; }

    private:
        ShaderEditor() = default;
        ~ShaderEditor() = default;
        ShaderEditor(const ShaderEditor&) = delete;
        ShaderEditor& operator=(const ShaderEditor&) = delete;

        std::string m_vertexShaderPath;
        std::string m_pixelShaderPath;
        std::function<void()> m_reloadCallback;
        bool m_enabled;
        
        // File modification times
        struct FileTime {
            unsigned long long lastWriteTime;
        };
        FileTime m_vertexShaderTime;
        FileTime m_pixelShaderTime;
    };
}

