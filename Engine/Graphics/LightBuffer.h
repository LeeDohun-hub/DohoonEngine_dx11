#pragma once

#include <DirectXMath.h>

using namespace DirectX;

namespace Engine {
    // Light data structure for shader (must match HLSL)
    // Must be aligned to 16 bytes for constant buffers
    struct __declspec(align(16)) LightData {
        XMFLOAT3 position;
        float padding1;
        XMFLOAT3 direction;
        float padding2;
        XMFLOAT3 color;
        float intensity;
        XMFLOAT4 properties;  // x: type, y: range, z: innerCone, w: outerCone
    };

    // Light buffer must be aligned to 16 bytes
    struct __declspec(align(16)) LightBuffer {
        LightData lights[8];  // Maximum 8 lights
        XMFLOAT3 ambientColor;
        float padding;
        int lightCount;
        XMFLOAT3 padding2;
    };
}

