#ifndef ENGINE_VERTEX_ARRAY_H
#define ENGINE_VERTEX_ARRAY_H

#include "Buffer.h"

namespace Engine {

    class VertexArray {
    public:
        VertexArray();
        ~VertexArray();

        void Bind() const;
        void Unbind() const;

        void AddVertexBuffer(const std::shared_ptr<VertexBuffer>& vertexBuffer, uint32_t stride);
        void SetIndexBuffer(const std::shared_ptr<IndexBuffer>& indexBuffer);

    private:
        uint32_t m_RendererID;
        std::vector<std::shared_ptr<VertexBuffer>> m_VertexBuffers;
        std::shared_ptr<IndexBuffer> m_IndexBuffer;
    };

}

#endif // ENGINE_VERTEX_ARRAY_H
