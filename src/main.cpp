#include <iostream>
#include <string>

#ifndef _WIN32
#include "farm/farm_main.h"
#endif

#include "image/image.h"
#include "output/jpeg_saver.h"
#include "scene/scene_reader.h"

int main(int argc, char* argv[]) {
#ifndef _WIN32
    if (argc >= 2) {
        std::string mode = argv[1];
        if (mode == "controller" || mode == "worker" || mode == "demo") {
            return runFarm(argc, argv);
        }
    }
#else
    (void)argc;
    (void)argv;
#endif

    SceneData data = readScene("scenes/set-1/set.json");

    Image image = data.camera.render(data.scene, data.width, data.height);

    std::string path = "image.jpeg";
    JpegSaver saver;
    saver.save(image, path);
    std::cout << path << "\n";
    return 0;
}
