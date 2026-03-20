#ifndef HIERARCHY_PANEL_H
#define HIERARCHY_PANEL_H

#include <memory>
#include "Engine/Scene/Scene.h"
#include "Engine/Scene/Entity.h"

namespace Engine {

    class HierarchyPanel {
    public:
        HierarchyPanel() = default;
        HierarchyPanel(const std::shared_ptr<Scene>& context);

        void SetContext(const std::shared_ptr<Scene>& context);

        void OnImGuiRender();

    private:
        void DrawEntityNode(Entity entity);
        void DrawComponents(Entity entity);

    private:
        std::shared_ptr<Scene> m_Context;
        entt::entity m_SelectedContext{ entt::null };
    };

}

#endif // HIERARCHY_PANEL_H
