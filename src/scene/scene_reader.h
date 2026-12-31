#pragma once

#include <map>
#include <string>

#include "render/camera.h"
#include "scene/scene.h"

struct SceneData {
    int width;
    int height;
    Camera camera;
    Scene scene;
};

SceneData readScene(const std::string& path);
// The worker reads the scene the controller sent, and the OBJ files that came with it.
SceneData readSceneText(const std::string& jsonText,
                        const std::map<std::string, std::string>& files);
