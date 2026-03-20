#ifndef ENGINE_SCENE_H
#define ENGINE_SCENE_H

#include <entt/entt.hpp>
#include <string>

namespace Engine {

    class Entity;

    class Scene {
    public:
        Scene();
        ~Scene() = default;

        Entity CreateEntity(const std::string& name = "Untitled Entity");
        void DestroyEntity(Entity entity);

        static std::shared_ptr<Scene> Copy(const std::shared_ptr<Scene>& other);

        void OnUpdateEditor(float dt);
        void OnUpdateRuntime(float dt);
        void OnViewportResize(uint32_t width, uint32_t height);

        // Physics runtime
        void OnRuntimeStart();
        void OnRuntimeStop();

    private:
        entt::registry m_Registry;
        uint32_t m_ViewportWidth = 0, m_ViewportHeight = 0;

        void* m_PhysicsWorld = nullptr; // b2World*

        friend class Entity;
        friend class HierarchyPanel;
    };

}

#endif // ENGINE_SCENE_H
