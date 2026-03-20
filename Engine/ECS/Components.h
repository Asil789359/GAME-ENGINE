#ifndef ENGINE_COMPONENTS_H
#define ENGINE_COMPONENTS_H

#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace Engine {

    struct TagComponent {
        std::string Tag;
        TagComponent() = default;
        TagComponent(const std::string& tag) : Tag(tag) {}
    };

    struct TransformComponent {
        glm::vec3 Translation = { 0.0f, 0.0f, 0.0f };
        glm::vec3 Rotation = { 0.0f, 0.0f, 0.0f };
        glm::vec3 Scale = { 1.0f, 1.0f, 1.0f };

        TransformComponent() = default;
        TransformComponent(const glm::vec3& translation) : Translation(translation) {}

        glm::mat4 GetTransform() const {
            return glm::translate(glm::mat4(1.0f), Translation)
                * glm::rotate(glm::mat4(1.0f), Rotation.x, { 1, 0, 0 })
                * glm::rotate(glm::mat4(1.0f), Rotation.y, { 0, 1, 0 })
                * glm::rotate(glm::mat4(1.0f), Rotation.z, { 0, 0, 1 })
                * glm::scale(glm::mat4(1.0f), Scale);
        }
    };

    struct SpriteRendererComponent {
        glm::vec4 Color{ 1.0f, 1.0f, 1.0f, 1.0f };
        SpriteRendererComponent() = default;
        SpriteRendererComponent(const glm::vec4& color) : Color(color) {}
    };

    struct CameraComponent {
        float FOV = 45.0f;
        float AspectRatio = 1.778f;
        float NearPlane = 0.1f;
        float FarPlane = 1000.0f;

        bool Primary = true;
        bool FixedAspectRatio = false;

        CameraComponent() = default;
    };

    // --- Physics Components ---

    struct Rigidbody2DComponent {
        enum class BodyType { Static = 0, Kinematic, Dynamic };
        BodyType Type = BodyType::Static;
        bool FixedRotation = false;

        // Storage for runtime data
        void* RuntimeBody = nullptr;

        Rigidbody2DComponent() = default;
    };

    struct BoxCollider2DComponent {
        glm::vec2 Offset = { 0.0f, 0.0f };
        glm::vec2 Size = { 0.5f, 0.5f };

        float Density = 1.0f;
        float Friction = 0.5f;
        float Restitution = 0.0f;
        float RestitutionThreshold = 0.5f;

        void* RuntimeFixture = nullptr;

        BoxCollider2DComponent() = default;
    };

    // --- PBR Rendering Components ---

    struct MeshComponent {
        std::string FilePath;
        MeshComponent() = default;
        MeshComponent(const std::string& path) : FilePath(path) {}
    };

    struct MaterialComponent {
        glm::vec4 Albedo = { 1.0f, 1.0f, 1.0f, 1.0f };
        float Metallic = 0.0f;
        float Roughness = 0.5f;
        float AO = 1.0f;

        MaterialComponent() = default;
    };

    struct PointLightComponent {
        glm::vec3 Color = { 1.0f, 1.0f, 1.0f };
        float Intensity = 1.0f;
        float Radius = 10.0f;

        PointLightComponent() = default;
    };

}

#endif // ENGINE_COMPONENTS_H
