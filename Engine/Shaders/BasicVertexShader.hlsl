cbuffer MatrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
};

struct VertexInput
{
    float3 position : POSITION;
    float2 texCoord : TEXCOORD0;
    float3 normal : NORMAL;
};

struct PixelInput
{
    float4 position : SV_POSITION;
    float2 texCoord : TEXCOORD0;
    float3 normal : NORMAL;
    float3 worldPos : POSITION1;
};

PixelInput main(VertexInput input)
{
    PixelInput output;

    // Transform position through the pipeline
    // Note: Matrices are already transposed, so we use the correct multiplication order
    float4 worldPosition = mul(float4(input.position, 1.0f), worldMatrix);
    float4 viewPosition = mul(worldPosition, viewMatrix);
    output.position = mul(viewPosition, projectionMatrix);
    
    // Pass through texture coordinates and normal
    output.texCoord = input.texCoord;
    
    // Transform normal to world space (using 3x3 part of world matrix)
    float3x3 worldMatrix3x3 = (float3x3)worldMatrix;
    output.normal = mul(input.normal, worldMatrix3x3);
    output.normal = normalize(output.normal);
    
    // Pass world position for lighting calculations
    output.worldPos = worldPosition.xyz;
    
    return output;
}

