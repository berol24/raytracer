#include "scene/scene_reader.h"

#include <filesystem>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include <nlohmann/json.hpp>

#include "geometry/mesh.h"
#include "geometry/obj_reader.h"
#include "geometry/plane.h"
#include "geometry/sphere.h"
#include "material/material.h"
#include "material/mirror.h"

using nlohmann::json;

namespace {

Vector readVector(const json& value) {
    return Vector(value.at("x").get<double>(), value.at("y").get<double>(), value.at("z").get<double>());
}

Colour readColour(const json& value) {
    return Colour(value.at("r").get<double>(), value.at("g").get<double>(), value.at("b").get<double>());
}

std::unique_ptr<Material> readMaterial(const json& value) {
    Colour colour = readColour(value.at("colour"));
    double reflectivity = value.at("reflectivity").get<double>();
    if (reflectivity == 0.0) {
        return std::make_unique<Material>(colour);
    }
    if (reflectivity > 0.0) {
        return std::make_unique<Mirror>(colour, reflectivity);
    }
    throw std::invalid_argument("Material reflectivity must not be negative");
}

}

SceneData readScene(const std::string& path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("Unable to open scene file: " + path);
    }

    json document;
    input >> document;

    const json& image = document.at("image");
    const json& camera = document.at("camera");
    Vector sunDirection = readVector(document.at("sun").at("direction"));
    Scene scene((-1.0 * sunDirection).normalised());
    scene.setReflectionLimit(document.at("reflections").get<int>());
    scene.setAmbient(document.at("ambient").get<double>());
    scene.setBackground(readColour(document.at("background")));

    for (const json& object : document.at("objects")) {
        std::string type = object.at("type").get<std::string>();
        std::unique_ptr<Material> material = readMaterial(object.at("material"));
        if (type == "sphere") {
            scene.add(std::make_unique<Sphere>(
                readVector(object.at("position")),
                object.at("radius").get<double>(),
                std::move(material)));
        } else if (type == "plane") {
            scene.add(std::make_unique<Plane>(
                readVector(object.at("position")),
                readVector(object.at("normal")),
                std::move(material)));
        } else if (type == "mesh") {
            std::filesystem::path objPath =
                std::filesystem::path(path).parent_path() / object.at("obj").get<std::string>();
            scene.add(std::make_unique<Mesh>(
                readVector(object.at("position")),
                readObj(objPath.string()),
                std::move(material)));
        } else {
            throw std::invalid_argument("Unsupported scene object type: " + type);
        }
    }

    return SceneData{
        image.at("width").get<int>(),
        image.at("height").get<int>(),
        Camera(
            readVector(camera.at("eye")),
            readVector(camera.at("screenCentre")),
            camera.at("screenWidth").get<double>()),
        std::move(scene)};
}
