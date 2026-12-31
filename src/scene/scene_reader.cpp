#include "scene/scene_reader.h"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <memory>
#include <set>
#include <sstream>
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

[[noreturn]] void refuse(const std::string& reason) {
    throw std::invalid_argument(reason);
}

void skipSpace(const std::string& text, std::size_t& i) {
    while (i < text.size() && (text[i] == ' ' || text[i] == '\n' || text[i] == '\r' || text[i] == '\t')) {
        i++;
    }
}

std::string readJsonString(const std::string& text, std::size_t& i) {
    if (i >= text.size() || text[i] != '"') {
        refuse("scene JSON is not valid");
    }
    i++;
    std::string value;
    while (i < text.size() && text[i] != '"') {
        if (text[i] == '\\' && i + 1 < text.size()) {
            value.push_back(text[i + 1]);
            i += 2;
        } else {
            value.push_back(text[i]);
            i++;
        }
    }
    if (i >= text.size()) {
        refuse("scene JSON is not valid");
    }
    i++;
    return value;
}

void skipJsonValue(const std::string& text, std::size_t& i);

void checkNoDuplicateKeys(const std::string& text, std::size_t& i) {
    skipSpace(text, i);
    if (i >= text.size()) {
        refuse("scene JSON is not valid");
    }
    if (text[i] == '{') {
        i++;
        std::set<std::string> keys;
        skipSpace(text, i);
        if (i < text.size() && text[i] == '}') {
            i++;
            return;
        }
        while (i < text.size()) {
            skipSpace(text, i);
            std::string key = readJsonString(text, i);
            if (!keys.insert(key).second) {
                refuse("repeated field " + key);
            }
            skipSpace(text, i);
            if (i >= text.size() || text[i] != ':') {
                refuse("scene JSON is not valid");
            }
            i++;
            checkNoDuplicateKeys(text, i);
            skipSpace(text, i);
            if (i < text.size() && text[i] == ',') {
                i++;
                continue;
            }
            if (i < text.size() && text[i] == '}') {
                i++;
                return;
            }
            refuse("scene JSON is not valid");
        }
        refuse("scene JSON is not valid");
    }
    if (text[i] == '[') {
        i++;
        skipSpace(text, i);
        if (i < text.size() && text[i] == ']') {
            i++;
            return;
        }
        while (i < text.size()) {
            checkNoDuplicateKeys(text, i);
            skipSpace(text, i);
            if (i < text.size() && text[i] == ',') {
                i++;
                continue;
            }
            if (i < text.size() && text[i] == ']') {
                i++;
                return;
            }
            refuse("scene JSON is not valid");
        }
        refuse("scene JSON is not valid");
    }
    skipJsonValue(text, i);
}

void skipJsonValue(const std::string& text, std::size_t& i) {
    skipSpace(text, i);
    if (i >= text.size()) {
        refuse("scene JSON is not valid");
    }
    if (text[i] == '"') {
        readJsonString(text, i);
        return;
    }
    if (text[i] == '{' || text[i] == '[') {
        checkNoDuplicateKeys(text, i);
        return;
    }
    while (i < text.size() && text[i] != ',' && text[i] != '}' && text[i] != ']' &&
           text[i] != ' ' && text[i] != '\n' && text[i] != '\r' && text[i] != '\t') {
        i++;
    }
}

void refuseUnknown(const json& object, const std::set<std::string>& allowed, bool ignoreUnknown) {
    if (!object.is_object()) {
        refuse("expected a JSON object");
    }
    for (auto it = object.begin(); it != object.end(); ++it) {
        if (allowed.count(it.key()) == 0) {
            if (ignoreUnknown) {
                continue;
            }
            refuse("unknown field " + it.key());
        }
    }
}

double readNumber(const json& object, const std::string& field) {
    if (!object.contains(field) || !object[field].is_number()) {
        refuse("missing or invalid " + field);
    }
    return object[field].get<double>();
}

int readInteger(const json& object, const std::string& field) {
    if (!object.contains(field) || !object[field].is_number_integer()) {
        refuse("missing or invalid " + field);
    }
    return object[field].get<int>();
}

Vector readVector(const json& value, const std::string& field) {
    if (!value.is_object()) {
        refuse("invalid " + field);
    }
    refuseUnknown(value, {"x", "y", "z"}, false);
    return Vector(readNumber(value, "x"), readNumber(value, "y"), readNumber(value, "z"));
}

Colour readColour(const json& value, const std::string& field) {
    if (!value.is_object()) {
        refuse("invalid " + field);
    }
    refuseUnknown(value, {"r", "g", "b"}, false);
    double r = readNumber(value, "r");
    double g = readNumber(value, "g");
    double b = readNumber(value, "b");
    if (r < 0 || r > 1 || g < 0 || g > 1 || b < 0 || b > 1) {
        refuse(field + " is outside 0 to 1");
    }
    return Colour(r, g, b);
}

std::unique_ptr<Material> readMaterial(const json& value, bool ignoreUnknown) {
    refuseUnknown(value, {"colour", "reflectivity"}, ignoreUnknown);
    Colour colour = readColour(value.at("colour"), "colour");
    double reflectivity = readNumber(value, "reflectivity");
    if (reflectivity < 0.0 || reflectivity > 1.0) {
        refuse("reflectivity is outside 0 to 1");
    }
    if (reflectivity == 0.0) {
        return std::make_unique<Material>(colour);
    }
    return std::make_unique<Mirror>(colour, reflectivity);
}

bool knownMinor(const std::string& version) {
    return version == "1.0";
}

std::string readVersion(const json& document) {
    if (!document.contains("version")) {
        return "1.0";
    }
    if (!document["version"].is_string()) {
        refuse("version must be a string");
    }
    std::string version = document["version"].get<std::string>();
    if (version.size() < 3 || version[1] != '.') {
        refuse("unknown version " + version);
    }
    if (version[0] != '1') {
        refuse("unknown version " + version);
    }
    return version;
}

bool badObjPath(const std::string& path) {
    if (path.empty() || path[0] == '/' || path.find(':') != std::string::npos) {
        return true;
    }
    std::stringstream parts(path);
    std::string part;
    while (std::getline(parts, part, '/')) {
        if (part == "..") {
            return true;
        }
    }
    return false;
}

SceneData readDocument(const json& document, const std::string& folder,
                       const std::map<std::string, std::string>* files) {
    std::string version = readVersion(document);
    bool ignoreUnknown = !knownMinor(version);
    refuseUnknown(document,
                  {"version", "image", "camera", "reflections", "ambient", "background", "sun",
                   "objects"},
                  ignoreUnknown);

    const json& image = document.at("image");
    refuseUnknown(image, {"width", "height"}, ignoreUnknown);
    int width = readInteger(image, "width");
    int height = readInteger(image, "height");
    if (width < 1 || height < 1) {
        refuse("image size must be at least 1");
    }

    const json& camera = document.at("camera");
    refuseUnknown(camera, {"eye", "screenCentre", "screenWidth"}, ignoreUnknown);
    Vector eye = readVector(camera.at("eye"), "eye");
    Vector screenCentre = readVector(camera.at("screenCentre"), "screenCentre");
    double screenWidth = readNumber(camera, "screenWidth");
    if (screenWidth <= 0) {
        refuse("screenWidth must be above 0");
    }
    Vector look = screenCentre - eye;
    if (look.length() == 0) {
        refuse("screenCentre must not equal eye");
    }
    Vector forward = look.normalised();
    if (std::abs(forward.x()) < 1e-12 && std::abs(forward.z()) < 1e-12) {
        refuse("camera looks straight up or down");
    }

    int reflections = readInteger(document, "reflections");
    if (reflections < 0) {
        refuse("reflections must be at least 0");
    }
    double ambient = readNumber(document, "ambient");
    if (ambient < 0 || ambient > 1) {
        refuse("ambient is outside 0 to 1");
    }

    const json& sun = document.at("sun");
    refuseUnknown(sun, {"direction"}, ignoreUnknown);
    Vector sunDirection = readVector(sun.at("direction"), "sun.direction");
    if (sunDirection.length() == 0) {
        refuse("sun.direction must not be zero");
    }

    Scene scene((-1.0 * sunDirection).normalised());
    scene.setReflectionLimit(reflections);
    scene.setAmbient(ambient);
    scene.setBackground(readColour(document.at("background"), "background"));

    if (!document.at("objects").is_array()) {
        refuse("objects must be an array");
    }
    for (const json& object : document.at("objects")) {
        refuseUnknown(object, {"type", "name", "position", "material", "radius", "normal", "obj"},
                      ignoreUnknown);
        if (!object.contains("type") || !object["type"].is_string()) {
            refuse("object type is missing");
        }
        std::string type = object.at("type").get<std::string>();
        std::unique_ptr<Material> material = readMaterial(object.at("material"), ignoreUnknown);
        Vector position = readVector(object.at("position"), "position");
        if (type == "sphere") {
            double radius = readNumber(object, "radius");
            if (radius <= 0) {
                refuse("radius must be above 0");
            }
            scene.add(std::make_unique<Sphere>(position, radius, std::move(material)));
        } else if (type == "plane") {
            Vector normal = readVector(object.at("normal"), "normal");
            if (normal.length() == 0) {
                refuse("plane normal must not be zero");
            }
            scene.add(std::make_unique<Plane>(position, normal, std::move(material)));
        } else if (type == "mesh") {
            if (!object.contains("obj") || !object["obj"].is_string()) {
                refuse("mesh obj is missing");
            }
            std::string obj = object.at("obj").get<std::string>();
            if (badObjPath(obj)) {
                refuse("obj path is not inside the scene folder");
            }
            std::vector<ObjTriangle> triangles;
            if (files) {
                auto found = files->find(obj);
                if (found == files->end()) {
                    refuse("missing model " + obj);
                }
                triangles = readObjText(found->second);
            } else {
                std::filesystem::path objPath = std::filesystem::path(folder) / obj;
                triangles = readObj(objPath.string());
            }
            scene.add(std::make_unique<Mesh>(position, triangles, std::move(material)));
        } else {
            refuse("unknown object type " + type);
        }
    }

    return SceneData{width, height, Camera(eye, screenCentre, screenWidth), std::move(scene)};
}

json parseScene(const std::string& text) {
    std::size_t i = 0;
    checkNoDuplicateKeys(text, i);
    json document = json::parse(text, nullptr, false);
    if (document.is_discarded() || !document.is_object()) {
        refuse("scene is not a JSON object");
    }
    return document;
}

} // namespace

SceneData readScene(const std::string& path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("Unable to open scene file: " + path);
    }
    std::ostringstream text;
    text << input.rdbuf();
    json document = parseScene(text.str());
    std::string folder = std::filesystem::path(path).parent_path().string();
    return readDocument(document, folder, nullptr);
}

SceneData readSceneText(const std::string& jsonText,
                        const std::map<std::string, std::string>& files) {
    json document = parseScene(jsonText);
    return readDocument(document, "", &files);
}
