#include <iostream>
#include <string>

#include "image/image.h"
#include "output/jpeg_saver.h"
#include "scene/scene_reader.h"

int main() {
    SceneData data = readScene("scenes/set-1/set.json");

    Image image = data.camera.render(data.scene, data.width, data.height);

    std::string path = "image.jpeg";
    JpegSaver saver;
    saver.save(image, path);
    std::cout << path << "\n";
    return 0;
}
