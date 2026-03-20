#ifndef ENGINE_PHYSICS_H
#define ENGINE_PHYSICS_H

#include <glm/glm.hpp>

namespace Engine {

    struct Collision {
        bool Matched;
        glm::vec3 Normal;
        float Depth;
    };

    class Physics {
    public:
        static void Init();
        static void Step(float dt);

        static void SetGravity(const glm::vec3& gravity);
    private:
        static glm::vec3 s_Gravity;
    };

}

#endif // ENGINE_PHYSICS_H
