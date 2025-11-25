#pragma once

#include <string>
#include <unordered_map>
#include <chrono>
#include <vector>

namespace Engine {
    class Profiler {
    public:
        static Profiler& GetInstance();
        
        void BeginSample(const std::string& name);
        void EndSample(const std::string& name);
        
        float GetSampleTime(const std::string& name) const;
        const std::vector<std::pair<std::string, float>>& GetAllSamples() const;
        
        void Reset();
        void Update();
        
        // Frame statistics
        float GetFPS() const { return m_fps; }
        float GetFrameTime() const { return m_frameTime; }
        size_t GetDrawCalls() const { return m_drawCalls; }
        void IncrementDrawCalls() { m_drawCalls++; }
        void ResetDrawCalls() { m_drawCalls = 0; }
        
    private:
        Profiler() = default;
        ~Profiler() = default;
        Profiler(const Profiler&) = default;
        Profiler& operator=(const Profiler&) = default;
        
        struct Sample {
            std::chrono::high_resolution_clock::time_point startTime;
            float accumulatedTime = 0.0f;
            int callCount = 0;
        };
        
        std::unordered_map<std::string, Sample> m_samples;
        std::vector<std::pair<std::string, float>> m_sampleResults;
        
        float m_fps = 0.0f;
        float m_frameTime = 0.0f;
        size_t m_drawCalls = 0;
        
        std::chrono::high_resolution_clock::time_point m_lastFrameTime;
        std::chrono::high_resolution_clock::time_point m_fpsUpdateTime;
        int m_frameCount = 0;
    };
}

