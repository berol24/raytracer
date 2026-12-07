#pragma once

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
