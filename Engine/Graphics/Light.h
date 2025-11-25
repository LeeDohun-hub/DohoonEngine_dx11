#pragma once

#include <DirectXMath.h>
#include <d3d11.h>
#include <vector>

using namespace DirectX;

namespace Engine {
    enum class LightType {
        Directional,
        Point,
        Spot
    };

    struct Light {
        LightType type;
        XMFLOAT3 position;      // For Point and Spot lights
        XMFLOAT3 direction;     // For Directional and Spot lights
        XMFLOAT3 color;         // RGB color (0-1 range)
        float intensity;        // Light intensity
        float range;            // For Point and Spot lights
        float innerConeAngle;   // For Spot light (inner cone)
        float outerConeAngle;   // For Spot light (outer cone)
        bool enabled;
        
        Light() 
            : type(LightType::Directional)
            , position(0.0f, 0.0f, 0.0f)
            , direction(0.0f, -1.0f, 0.0f)
            , color(1.0f, 1.0f, 1.0f)
            , intensity(1.0f)
            , range(10.0f)
            , innerConeAngle(30.0f)
            , outerConeAngle(45.0f)
            , enabled(true)
        {}
    };

    class LightManager {
    public:
        static LightManager& GetInstance();
        
        void AddLight(const Light& light);
        void RemoveLight(size_t index);
        void ClearLights();
        const std::vector<Light>& GetLights() const { return m_lights; }
        std::vector<Light>& GetLights() { return m_lights; }
        size_t GetLightCount() const { return m_lights.size(); }
        
        // Get maximum number of lights supported by shader
        static constexpr size_t MAX_LIGHTS = 8;
        
    private:
        LightManager() = default;
        ~LightManager() = default;
        LightManager(const LightManager&) = delete;
        LightManager& operator=(const LightManager&) = delete;
        
        std::vector<Light> m_lights;
    };
}

