#version 450 core

layout(location = 0) out vec4 color;

in vec3 v_WorldPos;
in vec3 v_Normal;
in vec2 v_TexCoord;

uniform vec3 u_CameraPos;

// Material properties
uniform vec4 u_Albedo;
uniform float u_Metallic;
uniform float u_Roughness;
uniform float u_AO;

// Lights (Multiple Point lights)
struct PointLight {
    vec3 Position;
    vec3 Color;
    float Intensity;
    float Radius;
};
uniform PointLight u_PointLights[10];
uniform int u_PointLightCount;

const float PI = 3.14159265359;

// --- PBR Functions ---

float DistributionGGX(vec3 N, vec3 H, float roughness) {
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float NdotH2 = NdotH * NdotH;

    float nom   = a2;
    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    denom = PI * denom * denom;

    return nom / denom;
}

float GeometrySchlickGGX(float NdotV, float roughness) {
    float r = (roughness + 1.0);
    float k = (r * r) / 8.0;

    float nom   = NdotV;
    float denom = NdotV * (1.0 - k) + k;

    return nom / denom;
}

float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness) {
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    float ggx2 = GeometrySchlickGGX(NdotV, roughness);
    float ggx1 = GeometrySchlickGGX(NdotL, roughness);

    return ggx1 * ggx2;
}

vec3 fresnelSchlick(float cosTheta, vec3 F0) {
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

// --- Main Lighting Loop ---

void main() {
    vec3 N = normalize(v_Normal);
    vec3 V = normalize(u_CameraPos - v_WorldPos);

    vec3 F0 = vec3(0.04); 
    F0 = mix(F0, u_Albedo.rgb, u_Metallic);

    // reflectance equation
    vec3 Lo = vec3(0.0);
    for(int i = 0; i < u_PointLightCount; ++i) {
        // calculate per-light radiance
        vec3 L = normalize(u_PointLights[i].Position - v_WorldPos);
        vec3 H = normalize(V + L);
        float distance = length(u_PointLights[i].Position - v_WorldPos);
        float attenuation = 1.0 / (distance * distance);
        vec3 radiance = u_PointLights[i].Color * u_PointLights[i].Intensity * attenuation;

        // Cook-Torrance BRDF
        float NDF = DistributionGGX(N, H, u_Roughness);   
        float G   = GeometrySmith(N, V, L, u_Roughness);      
        vec3 F    = fresnelSchlick(max(dot(H, V), 0.0), F0);
           
        vec3 numerator    = NDF * G * F; 
        float denominator = 4.0 * max(dot(N, V), 0.0) * max(dot(N, L), 0.0) + 0.0001;
        vec3 specular = numerator / denominator;
        
        vec3 kS = F;
        vec3 kD = vec3(1.0) - kS;
        kD *= 1.0 - u_Metallic;	  

        float NdotL = max(dot(N, L), 0.0);        

        Lo += (kD * u_Albedo.rgb / PI + specular) * radiance * NdotL;
    }   
    
    // Ambient lighting (simple for now, later IBL)
    vec3 ambient = vec3(0.03) * u_Albedo.rgb * u_AO;
    vec3 res_color = ambient + Lo;

    // Tone mapping & Gamma correction
    res_color = res_color / (res_color + vec3(1.0));
    res_color = pow(res_color, vec3(1.0/2.2)); 

    color = vec4(res_color, 1.0);
}
