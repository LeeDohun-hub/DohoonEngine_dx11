#include "Light.h"

namespace Engine {
    LightManager& LightManager::GetInstance() {
        static LightManager instance;
        return instance;
    }

    void LightManager::AddLight(const Light& light) {
        if (m_lights.size() < MAX_LIGHTS) {
            m_lights.push_back(light);
        }
    }

    void LightManager::RemoveLight(size_t index) {
        if (index < m_lights.size()) {
            m_lights.erase(m_lights.begin() + index);
        }
    }

    void LightManager::ClearLights() {
        m_lights.clear();
    }
}

