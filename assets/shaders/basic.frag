#version 330 core

// Inputs from vertex shader
in vec3 vFragPos;       // Fragment position in world space
in vec3 vNormal;        // Normal in world space
in vec3 vColor;         // Vertex color
in vec2 vMaterial;      // Material properties (roughness, metallic)

// Uniforms
uniform vec3 uLightDir;         // Directional light direction (normalized)
uniform vec3 uLightColor;       // Light color
uniform vec3 uViewPos;          // Camera position in world space
uniform float uAmbientStrength; // Ambient light strength
uniform float uSpecularStrength;// Specular light strength

// Picking/Selection uniforms
uniform vec3 uHighlightColor;   // Highlight color (for hover/selection)
uniform float uHighlightStrength;// Highlight strength [0,1]

// Output
out vec4 FragColor;

void main()
{
    // Extract material properties
    float roughness = vMaterial.x;
    float metallic = vMaterial.y;
    
    // Normalize interpolated normal
    vec3 normal = normalize(vNormal);
    
    // --- Ambient component ---
    vec3 ambient = uAmbientStrength * uLightColor;
    
    // --- Diffuse component (Lambertian) ---
    float diff = max(dot(normal, -uLightDir), 0.0);
    vec3 diffuse = diff * uLightColor;
    
    // --- Specular component (Blinn-Phong) ---
    vec3 viewDir = normalize(uViewPos - vFragPos);
    vec3 halfDir = normalize(-uLightDir + viewDir);
    
    // Calculate shininess from roughness (inverse relationship)
    // roughness 0 = very shiny (high exponent), roughness 1 = very rough (low exponent)
    float shininess = mix(128.0, 4.0, roughness);
    
    float spec = pow(max(dot(normal, halfDir), 0.0), shininess);
    vec3 specular = uSpecularStrength * spec * uLightColor;
    
    // Modulate specular by metallic (metals have stronger specular)
    specular *= mix(0.3, 1.0, metallic);
    
    // --- Combine lighting components ---
    vec3 result = (ambient + diffuse + specular) * vColor;
    
    // --- Apply highlight (for hover/selection) ---
    if (uHighlightStrength > 0.0) {
        result = mix(result, uHighlightColor, uHighlightStrength);
    }
    
    // Output final color
    FragColor = vec4(result, 1.0);
}
