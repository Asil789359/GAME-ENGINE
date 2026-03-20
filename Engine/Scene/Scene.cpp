#include <box2d/box2d.h>

namespace Engine {

    static b2BodyType EngineToBox2D(Rigidbody2DComponent::BodyType type) {
        switch (type) {
            case Rigidbody2DComponent::BodyType::Static:    return b2_staticBody;
            case Rigidbody2DComponent::BodyType::Dynamic:   return b2_dynamicBody;
            case Rigidbody2DComponent::BodyType::Kinematic: return b2_kinematicBody;
        }
        return b2_staticBody;
    }

    Scene::Scene() {
    }

    Entity Scene::CreateEntity(const std::string& name) {
        Entity entity(m_Registry.create(), this);
        entity.AddComponent<TagComponent>(name.empty() ? "Entity" : name);
        entity.AddComponent<TransformComponent>();
        return entity;
    }

    void Scene::DestroyEntity(Entity entity) {
        m_Registry.destroy((entt::entity)entity);
    }

    template<typename T>
    static void CopyComponent(entt::registry& dst, entt::registry& src, const std::unordered_map<entt::entity, entt::entity>& entMap) {
        auto view = src.view<T>();
        for (auto e : view) {
            dst.emplace_or_replace<T>(entMap.at(e), src.get<T>(e));
        }
    }

    std::shared_ptr<Scene> Scene::Copy(const std::shared_ptr<Scene>& other) {
        std::shared_ptr<Scene> newScene = std::make_shared<Scene>();
        auto& srcRegistry = other->m_Registry;
        auto& dstRegistry = newScene->m_Registry;
        std::unordered_map<entt::entity, entt::entity> entMap;

        // Create entities
        auto idView = srcRegistry.view<TagComponent>();
        for (auto e : idView) {
            Entity newEnt = newScene->CreateEntity(srcRegistry.get<TagComponent>(e).Tag);
            entMap[e] = (entt::entity)newEnt;
        }

        // Copy components
        CopyComponent<TransformComponent>(dstRegistry, srcRegistry, entMap);
        CopyComponent<SpriteRendererComponent>(dstRegistry, srcRegistry, entMap);
        CopyComponent<Rigidbody2DComponent>(dstRegistry, srcRegistry, entMap);
        CopyComponent<BoxCollider2DComponent>(dstRegistry, srcRegistry, entMap);
        CopyComponent<CameraComponent>(dstRegistry, srcRegistry, entMap);

        return newScene;
    }

    void Scene::OnRuntimeStart() {
        m_PhysicsWorld = new b2World({ 0.0f, -9.81f });

        auto view = m_Registry.view<Rigidbody2DComponent>();
        for (auto e : view) {
            Entity entity = { e, this };
            auto& transform = entity.GetComponent<TransformComponent>();
            auto& rb2d = entity.GetComponent<Rigidbody2DComponent>();

            b2BodyDef bodyDef;
            bodyDef.type = EngineToBox2D(rb2d.Type);
            bodyDef.position.Set(transform.Translation.x, transform.Translation.y);
            bodyDef.angle = transform.Rotation.z;

            b2Body* body = ((b2World*)m_PhysicsWorld)->CreateBody(&bodyDef);
            body->SetFixedRotation(rb2d.FixedRotation);
            rb2d.RuntimeBody = body;

            if (entity.HasComponent<BoxCollider2DComponent>()) {
                auto& bc2d = entity.GetComponent<BoxCollider2DComponent>();

                b2PolygonShape boxShape;
                boxShape.SetAsBox(bc2d.Size.x * transform.Scale.x, bc2d.Size.y * transform.Scale.y);

                b2FixtureDef fixtureDef;
                fixtureDef.shape = &boxShape;
                fixtureDef.density = bc2d.Density;
                fixtureDef.friction = bc2d.Friction;
                fixtureDef.restitution = bc2d.Restitution;
                fixtureDef.restitutionThreshold = bc2d.RestitutionThreshold;
                body->CreateFixture(&fixtureDef);
            }
        }
    }

    void Scene::OnRuntimeStop() {
        delete (b2World*)m_PhysicsWorld;
        m_PhysicsWorld = nullptr;
    }

    void Scene::OnUpdateEditor(float dt) {
        // Render
        CameraComponent* mainCamera = nullptr;
        glm::mat4 cameraTransform;
        auto view = m_Registry.view<TransformComponent, CameraComponent>();
        for (auto entity : view) {
            auto& [transform, camera] = view.get<TransformComponent, CameraComponent>(entity);
            if (camera.Primary) {
                mainCamera = &camera;
                cameraTransform = transform.GetTransform();
                break;
            }
        }

        if (mainCamera) {
            glm::mat4 viewProj = glm::perspective(glm::radians(mainCamera->FOV), mainCamera->AspectRatio, mainCamera->NearPlane, mainCamera->FarPlane) * glm::inverse(cameraTransform);
            Renderer::BeginScene(viewProj, glm::vec3(cameraTransform[3]));

            // Lights
            auto lightView = m_Registry.view<TransformComponent, PointLightComponent>();
            int lightCount = 0;
            // (Note: In a real engine, we'd batch light data to the shader once)
            
            // Draw Meshes
            auto meshView = m_Registry.view<TransformComponent, MeshComponent, MaterialComponent>();
            for (auto entity : meshView) {
                auto& [transform, mesh, material] = meshView.get<TransformComponent, MeshComponent, MaterialComponent>(entity);
                
                // Renderer::SubmitPBR(mesh, material, transform.GetTransform());
            }

            Renderer::EndScene();
        }
    }

    void Scene::OnUpdateRuntime(float dt) {
        // Physics Simulation (Box2D)
        const int32_t velocityIterations = 6;
        const int32_t positionIterations = 2;
        ((b2World*)m_PhysicsWorld)->Step(dt, velocityIterations, positionIterations);

        // Sync Box2D to Transform
        auto view = m_Registry.view<Rigidbody2DComponent>();
        for (auto e : view) {
            Entity entity = { e, this };
            auto& transform = entity.GetComponent<TransformComponent>();
            auto& rb2d = entity.GetComponent<Rigidbody2DComponent>();

            b2Body* body = (b2Body*)rb2d.RuntimeBody;
            const auto& position = body->GetPosition();
            transform.Translation.x = position.x;
            transform.Translation.y = position.y;
            transform.Rotation.z = body->GetAngle();
        }

        // Render (same as editor but maybe with game-specific logic)
        OnUpdateEditor(dt);
    }

    void Scene::OnViewportResize(uint32_t width, uint32_t height) {
        m_ViewportWidth = width;
        m_ViewportHeight = height;

        auto view = m_Registry.view<CameraComponent>();
        for (auto entityHandle : view) {
            auto& camera = view.get<CameraComponent>(entityHandle);
            if (!camera.FixedAspectRatio) {
                camera.AspectRatio = (float)width / (float)height;
            }
        }
    }

}
