#include "Renderer.h"
#include <glad/glad.h>

namespace Engine {

    struct RendererData {
        glm::mat4 ViewProjectionMatrix;
        glm::vec3 CameraPosition;
    };

    static RendererData* s_Data = nullptr;

    void Renderer::Init() {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_MULTISAMPLE); // For anti-aliasing

        s_Data = new RendererData();
    }

    void Renderer::Shutdown() {
        delete s_Data;
    }

    void Renderer::BeginScene(const glm::mat4& viewProjection, const glm::vec3& cameraPos) {
        s_Data->ViewProjectionMatrix = viewProjection;
        s_Data->CameraPosition = cameraPos;
    }

    void Renderer::EndScene() {
    }

    void Renderer::Submit(const std::shared_ptr<Shader>& shader, const std::shared_ptr<VertexArray>& vertexArray, const glm::mat4& transform) {
        shader->Bind();
        shader->SetMat4("u_ViewProjection", s_Data->ViewProjectionMatrix);
        shader->SetMat4("u_Transform", transform);
        shader->SetFloat3("u_CameraPos", s_Data->CameraPosition);

        vertexArray->Bind();
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, nullptr); // Assume standard cube for now
    }

    void Renderer::SetClearColor(const glm::vec4& color) {
        glClearColor(color.r, color.g, color.b, color.a);
    }

    void Renderer::Clear() {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void Renderer::OnWindowResize(uint32_t width, uint32_t height) {
        glViewport(0, 0, width, height);
    }

}
