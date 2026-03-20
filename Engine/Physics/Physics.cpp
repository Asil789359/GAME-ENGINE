#include "Physics.h"

namespace Engine {

    glm::vec3 Physics::s_Gravity = { 0.0f, -9.81f, 0.0f };

    void Physics::Init() {
    }

    void Physics::Step(float dt) {
        // Here we would apply gravity to all entities with a Rigidbody component
        // Example:
        // for each entity:
        //    if has Rigidbody:
        //       velocity += s_Gravity * dt;
    }

    void Physics::SetGravity(const glm::vec3& gravity) {
        s_Gravity = gravity;
    }

}
