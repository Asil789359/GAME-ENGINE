#include "Shader.h"
#include "VertexArray.h"

namespace Engine {

    class Renderer {
    public:
        static void Init();
        static void Shutdown();

        static void SetClearColor(const glm::vec4& color);
        static void Clear();

        static void OnWindowResize(uint32_t width, uint32_t height);

        // PBR Rendering
        static void BeginScene(const glm::mat4& viewProjection, const glm::vec3& cameraPos);
        static void EndScene();

        static void Submit(const std::shared_ptr<Shader>& shader, const std::shared_ptr<VertexArray>& vertexArray, const glm::mat4& transform = glm::mat4(1.0f));
    };

}

#endif // ENGINE_RENDERER_H
