#ifndef ENGINE_SCENE_SERIALIZER_H
#define ENGINE_SCENE_SERIALIZER_H

#include "Scene.h"
#include <memory>

namespace Engine {

    class SceneSerializer {
    public:
        SceneSerializer(const std::shared_ptr<Scene>& scene);

        void Serialize(const std::string& filepath);
        void SerializeRuntime(const std::string& filepath);

        bool Deserialize(const std::string& filepath);
        bool DeserializeRuntime(const std::string& filepath);

    private:
        std::shared_ptr<Scene> m_Scene;
    };

}

#endif // ENGINE_SCENE_SERIALIZER_H
