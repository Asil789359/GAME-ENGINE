#include "HierarchyPanel.h"
#include <imgui.h>
#include "Engine/ECS/Components.h"
#include "Engine/Scene/Entity.h"

namespace Engine {

    HierarchyPanel::HierarchyPanel(const std::shared_ptr<Scene>& context) {
        SetContext(context);
    }

    void HierarchyPanel::SetContext(const std::shared_ptr<Scene>& context) {
        m_Context = context;
        m_SelectedContext = entt::null;
    }

    void HierarchyPanel::OnImGuiRender() {
        ImGui::Begin("Scene Hierarchy");

        if (m_Context) {
            m_Context->m_Registry.each([&](auto entityHandle) {
                Entity entity{ entityHandle , m_Context.get() };
                DrawEntityNode(entity);
            });

            if (ImGui::IsMouseDown(0) && ImGui::IsWindowHovered())
                m_SelectedContext = entt::null;
        }

        ImGui::End();

        ImGui::Begin("Inspector");
        if (m_SelectedContext != entt::null) {
            DrawComponents({ m_SelectedContext, m_Context.get() });
        }
        ImGui::End();
    }

    void HierarchyPanel::DrawEntityNode(Entity entity) {
        auto& tag = entity.GetComponent<TagComponent>().Tag;
        
        ImGuiTreeNodeFlags flags = ((m_SelectedContext == (entt::entity)entity) ? ImGuiTreeNodeFlags_Selected : 0) | ImGuiTreeNodeFlags_OpenOnArrow;
        bool opened = ImGui::TreeNodeEx((void*)(uint64_t)(uint32_t)entity, flags, tag.c_str());
        
        if (ImGui::IsItemClicked()) {
            m_SelectedContext = (entt::entity)entity;
        }

        if (opened) {
            // Drag and drop children or other nodes recursively here
            ImGui::TreePop();
        }
    }

    void HierarchyPanel::DrawComponents(Entity entity) {
        if (entity.HasComponent<TagComponent>()) {
            auto& tag = entity.GetComponent<TagComponent>().Tag;
            char buffer[256];
            memset(buffer, 0, sizeof(buffer));
            strcpy(buffer, tag.c_str());
            if (ImGui::InputText("Tag", buffer, sizeof(buffer))) {
                tag = std::string(buffer);
            }
        }

        if (entity.HasComponent<TransformComponent>()) {
            if (ImGui::TreeNodeEx((void*)typeid(TransformComponent).hash_code(), ImGuiTreeNodeFlags_DefaultOpen, "Transform")) {
                auto& tc = entity.GetComponent<TransformComponent>();
                ImGui::DragFloat3("Translation", &tc.Translation.x, 0.1f);
                ImGui::DragFloat3("Rotation", &tc.Rotation.x, 0.1f);
                ImGui::DragFloat3("Scale", &tc.Scale.x, 0.1f);
                ImGui::TreePop();
            }
        }

        if (entity.HasComponent<SpriteRendererComponent>()) {
            if (ImGui::TreeNodeEx((void*)typeid(SpriteRendererComponent).hash_code(), ImGuiTreeNodeFlags_DefaultOpen, "Sprite Renderer")) {
                auto& src = entity.GetComponent<SpriteRendererComponent>();
                ImGui::ColorEdit4("Color", &src.Color.r);
                ImGui::TreePop();
            }
        }

        if (entity.HasComponent<Rigidbody2DComponent>()) {
            if (ImGui::TreeNodeEx((void*)typeid(Rigidbody2DComponent).hash_code(), ImGuiTreeNodeFlags_DefaultOpen, "Rigidbody 2D")) {
                auto& rb2d = entity.GetComponent<Rigidbody2DComponent>();
                
                const char* bodyTypeStrings[] = { "Static", "Kinematic", "Dynamic" };
                const char* currentBodyTypeString = bodyTypeStrings[(int)rb2d.Type];
                if (ImGui::BeginCombo("Body Type", currentBodyTypeString)) {
                    for (int i = 0; i < 3; i++) {
                        bool isSelected = currentBodyTypeString == bodyTypeStrings[i];
                        if (ImGui::Selectable(bodyTypeStrings[i], isSelected)) {
                            currentBodyTypeString = bodyTypeStrings[i];
                            rb2d.Type = (Rigidbody2DComponent::BodyType)i;
                        }
                        if (isSelected) ImGui::SetItemDefaultFocus();
                    }
                    ImGui::EndCombo();
                }

                ImGui::Checkbox("Fixed Rotation", &rb2d.FixedRotation);
                ImGui::TreePop();
            }
        }

        if (entity.HasComponent<BoxCollider2DComponent>()) {
            if (ImGui::TreeNodeEx((void*)typeid(BoxCollider2DComponent).hash_code(), ImGuiTreeNodeFlags_DefaultOpen, " Box Collider 2D")) {
                auto& bc2d = entity.GetComponent<BoxCollider2DComponent>();
                ImGui::DragFloat2("Offset", &bc2d.Offset.x, 0.1f);
                ImGui::DragFloat2("Size", &bc2d.Size.x, 0.1f);
                ImGui::DragFloat("Density", &bc2d.Density, 0.1f, 0.0f, 1.0f);
                ImGui::DragFloat("Friction", &bc2d.Friction, 0.1f, 0.0f, 1.0f);
                ImGui::DragFloat("Restitution", &bc2d.Restitution, 0.1f, 0.0f, 1.0f);
                ImGui::TreePop();
            }
        }

        if (entity.HasComponent<MaterialComponent>()) {
            if (ImGui::TreeNodeEx((void*)typeid(MaterialComponent).hash_code(), ImGuiTreeNodeFlags_DefaultOpen, "Material (PBR)")) {
                auto& mat = entity.GetComponent<MaterialComponent>();
                ImGui::ColorEdit4("Albedo", &mat.Albedo.r);
                ImGui::DragFloat("Metallic", &mat.Metallic, 0.01f, 0.0f, 1.0f);
                ImGui::DragFloat("Roughness", &mat.Roughness, 0.01f, 0.0f, 1.0f);
                ImGui::DragFloat("Ambient Occlusion", &mat.AO, 0.01f, 0.0f, 1.0f);
                ImGui::TreePop();
            }
        }

        if (entity.HasComponent<PointLightComponent>()) {
            if (ImGui::TreeNodeEx((void*)typeid(PointLightComponent).hash_code(), ImGuiTreeNodeFlags_DefaultOpen, "Point Light")) {
                auto& pl = entity.GetComponent<PointLightComponent>();
                ImGui::ColorEdit3("Color", &pl.Color.r);
                ImGui::DragFloat("Intensity", &pl.Intensity, 1.0f, 0.0f, 1000.0f);
                ImGui::DragFloat("Radius", &pl.Radius, 0.1f, 0.0f, 100.0f);
                ImGui::TreePop();
            }
        }
    }

}
