#include "ShaderEditor.h"
#include <filesystem>
#include <iostream>
#include <chrono>

namespace Engine {
    ShaderEditor& ShaderEditor::GetInstance() {
        static ShaderEditor instance;
        return instance;
    }

    void ShaderEditor::SetShaderPath(const std::string& vertexPath, const std::string& pixelPath) {
        m_vertexShaderPath = vertexPath;
        m_pixelShaderPath = pixelPath;
        m_enabled = true;

        // Get initial file times
        if (std::filesystem::exists(vertexPath)) {
            auto ftime = std::filesystem::last_write_time(vertexPath);
            m_vertexShaderTime.lastWriteTime = std::chrono::duration_cast<std::chrono::seconds>(
                ftime.time_since_epoch()).count();
        }

        if (std::filesystem::exists(pixelPath)) {
            auto ftime = std::filesystem::last_write_time(pixelPath);
            m_pixelShaderTime.lastWriteTime = std::chrono::duration_cast<std::chrono::seconds>(
                ftime.time_since_epoch()).count();
        }
    }

    void ShaderEditor::SetReloadCallback(std::function<void()> callback) {
        m_reloadCallback = callback;
    }

    void ShaderEditor::CheckForChanges() {
        if (!m_enabled) {
            return;
        }

        bool needsReload = false;

        // Check vertex shader
        if (std::filesystem::exists(m_vertexShaderPath)) {
            auto ftime = std::filesystem::last_write_time(m_vertexShaderPath);
            auto currentTime = std::chrono::duration_cast<std::chrono::seconds>(
                ftime.time_since_epoch()).count();
            
            if (currentTime != m_vertexShaderTime.lastWriteTime) {
                m_vertexShaderTime.lastWriteTime = currentTime;
                needsReload = true;
            }
        }

        // Check pixel shader
        if (std::filesystem::exists(m_pixelShaderPath)) {
            auto ftime = std::filesystem::last_write_time(m_pixelShaderPath);
            auto currentTime = std::chrono::duration_cast<std::chrono::seconds>(
                ftime.time_since_epoch()).count();
            
            if (currentTime != m_pixelShaderTime.lastWriteTime) {
                m_pixelShaderTime.lastWriteTime = currentTime;
                needsReload = true;
            }
        }

        if (needsReload && m_reloadCallback) {
            std::cout << "Shader files changed, reloading..." << std::endl;
            m_reloadCallback();
        }
    }

    void ShaderEditor::ReloadShaders() {
        if (m_reloadCallback) {
            m_reloadCallback();
        }
    }
}

