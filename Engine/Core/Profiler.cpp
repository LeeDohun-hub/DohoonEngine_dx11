#include "Profiler.h"
#include <algorithm>

namespace Engine {
    Profiler& Profiler::GetInstance() {
        static Profiler instance;
        // Initialize time points on first access
        static bool initialized = false;
        if (!initialized) {
            instance.m_lastFrameTime = std::chrono::high_resolution_clock::now();
            instance.m_fpsUpdateTime = std::chrono::high_resolution_clock::now();
            initialized = true;
        }
        return instance;
    }

    void Profiler::BeginSample(const std::string& name) {
        m_samples[name].startTime = std::chrono::high_resolution_clock::now();
    }

    void Profiler::EndSample(const std::string& name) {
        auto it = m_samples.find(name);
        if (it != m_samples.end()) {
            auto endTime = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - it->second.startTime);
            it->second.accumulatedTime += duration.count() / 1000.0f;  // Convert to milliseconds
            it->second.callCount++;
        }
    }

    float Profiler::GetSampleTime(const std::string& name) const {
        auto it = m_samples.find(name);
        if (it != m_samples.end() && it->second.callCount > 0) {
            return it->second.accumulatedTime / it->second.callCount;
        }
        return 0.0f;
    }

    const std::vector<std::pair<std::string, float>>& Profiler::GetAllSamples() const {
        return m_sampleResults;
    }

    void Profiler::Reset() {
        for (auto& pair : m_samples) {
            pair.second.accumulatedTime = 0.0f;
            pair.second.callCount = 0;
        }
    }

    void Profiler::Update() {
        // Update FPS
        auto currentTime = std::chrono::high_resolution_clock::now();
        auto frameDuration = std::chrono::duration_cast<std::chrono::microseconds>(currentTime - m_lastFrameTime);
        m_frameTime = frameDuration.count() / 1000.0f;  // Convert to milliseconds
        m_lastFrameTime = currentTime;
        
        m_frameCount++;
        auto fpsDuration = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - m_fpsUpdateTime);
        if (fpsDuration.count() >= 1000) {
            m_fps = (m_frameCount * 1000.0f) / fpsDuration.count();
            m_frameCount = 0;
            m_fpsUpdateTime = currentTime;
        }
        
        // Update sample results
        m_sampleResults.clear();
        for (auto& pair : m_samples) {
            if (pair.second.callCount > 0) {
                float avgTime = pair.second.accumulatedTime / pair.second.callCount;
                m_sampleResults.push_back({ pair.first, avgTime });
                // Reset for next frame
                pair.second.accumulatedTime = 0.0f;
                pair.second.callCount = 0;
            }
        }
        
        // Sort by time (descending)
        std::sort(m_sampleResults.begin(), m_sampleResults.end(),
            [](const auto& a, const auto& b) { return a.second > b.second; });
    }
}

