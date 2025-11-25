Texture2D texture0 : register(t0);
SamplerState sampler0 : register(s0);

cbuffer LightBuffer : register(b1)
{
    struct LightData
    {
        float3 position;
        float padding1;
        float3 direction;
        float padding2;
        float3 color;
        float intensity;
        float4 properties;  // x: type, y: range, z: innerCone, w: outerCone
    };
    
    LightData lights[8];
    float3 ambientColor;
    float padding;
    int lightCount;
    float3 padding2;
};

struct PixelInput
{
    float4 position : SV_POSITION;
    float2 texCoord : TEXCOORD0;
    float3 normal : NORMAL;
    float3 worldPos : POSITION1;
};

float3 CalculateLighting(LightData light, float3 normal, float3 worldPos, float3 viewDir)
{
    float3 lightColor = float3(0, 0, 0);
    int lightType = (int)light.properties.x;
    
    if (lightType == 0) // Directional
    {
        float3 lightDir = normalize(-light.direction);
        float NdotL = max(dot(normal, lightDir), 0.0f);
        lightColor = light.color * light.intensity * NdotL;
    }
    else if (lightType == 1) // Point
    {
        float3 lightDir = light.position - worldPos;
        float distance = length(lightDir);
        lightDir = normalize(lightDir);
        
        // Attenuation
        float range = light.properties.y;
        float attenuation = 1.0f - saturate(distance / range);
        attenuation *= attenuation; // Smooth falloff
        
        float NdotL = max(dot(normal, lightDir), 0.0f);
        lightColor = light.color * light.intensity * NdotL * attenuation;
    }
    else if (lightType == 2) // Spot
    {
        float3 lightDir = light.position - worldPos;
        float distance = length(lightDir);
        lightDir = normalize(lightDir);
        
        // Spot light cone
        float3 spotDir = normalize(-light.direction);
        float cosAngle = dot(lightDir, spotDir);
        float innerCone = cos(radians(light.properties.z));
        float outerCone = cos(radians(light.properties.w));
        float spotFactor = saturate((cosAngle - outerCone) / (innerCone - outerCone));
        
        // Attenuation
        float range = light.properties.y;
        float attenuation = 1.0f - saturate(distance / range);
        attenuation *= attenuation;
        
        float NdotL = max(dot(normal, lightDir), 0.0f);
        lightColor = light.color * light.intensity * NdotL * attenuation * spotFactor;
    }
    
    return lightColor;
}

float4 main(PixelInput input) : SV_TARGET
{
    // Sample texture
    float4 texColor = texture0.Sample(sampler0, input.texCoord);
    
    // If texture is black (likely not loaded), use a default color
    float textureExists = step(0.01f, texColor.r + texColor.g + texColor.b);
    float3 defaultColor = float3(0.8f, 0.8f, 0.8f);
    float3 materialColor = lerp(defaultColor, texColor.rgb, textureExists);
    
    // Calculate lighting from all lights
    float3 viewDir = normalize(-input.worldPos); // Simplified view direction
    float3 totalLight = ambientColor;
    
    for (int i = 0; i < lightCount && i < 8; i++)
    {
        totalLight += CalculateLighting(lights[i], input.normal, input.worldPos, viewDir);
    }
    
    // Apply lighting to material
    float3 finalColor = materialColor * totalLight;
    
    // Ensure minimum brightness
    finalColor = max(finalColor, float3(0.05f, 0.05f, 0.05f));
    
    return float4(finalColor, texColor.a);
}

