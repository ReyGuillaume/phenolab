#version 330 core

// Vertex attributes
layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec3 aColor;
layout(location = 3) in vec2 aMaterial; // x: roughness, y: metallic

// Uniforms
uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform mat3 uNormalMatrix; // For transforming normals (inverse transpose of model)

// Outputs to fragment shader
out vec3 vFragPos;      // Fragment position in world space
out vec3 vNormal;       // Normal in world space
out vec3 vColor;        // Vertex color
out vec2 vMaterial;     // Material properties (roughness, metallic)

void main()
{
    // Transform position to world space
    vec4 worldPos = uModel * vec4(aPosition, 1.0);
    vFragPos = worldPos.xyz;
    
    // Transform normal to world space (using normal matrix to handle non-uniform scaling)
    vNormal = normalize(uNormalMatrix * aNormal);
    
    // Pass through color and material
    vColor = aColor;
    vMaterial = aMaterial;
    
    // Final position in clip space
    gl_Position = uProjection * uView * worldPos;
}
