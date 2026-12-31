#include "geometry/obj_reader.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

int vertexIndex(const std::string& token, int vertexCount) {
    std::size_t slash = token.find('/');
    int index = std::stoi(token.substr(0, slash));
    if (index < 0) {
        index = vertexCount + index + 1;
    }
    return index;
}

Vector corner(const std::vector<Vector>& corners, int index) {
    if (index < 1 || index > static_cast<int>(corners.size())) {
        throw std::runtime_error("OBJ face index names no vertex");
    }
    return corners[static_cast<std::size_t>(index - 1)];
}

} // namespace

std::vector<ObjTriangle> readObjText(const std::string& text) {
    std::vector<Vector> corners;
    std::vector<ObjTriangle> triangles;
    std::istringstream input(text);
    std::string line;
    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        std::istringstream stream(line);
        std::string kind;
        stream >> kind;
        if (kind == "v") {
            double x = 0.0;
            double y = 0.0;
            double z = 0.0;
            stream >> x >> y >> z;
            corners.push_back(Vector(x, y, z));
        } else if (kind == "f") {
            std::vector<int> indices;
            std::string token;
            while (stream >> token) {
                indices.push_back(vertexIndex(token, static_cast<int>(corners.size())));
            }
            if (indices.size() < 3) {
                throw std::runtime_error("OBJ face has fewer than 3 vertices");
            }
            for (std::size_t i = 1; i + 1 < indices.size(); i++) {
                triangles.push_back(ObjTriangle{
                    corner(corners, indices[0]),
                    corner(corners, indices[i]),
                    corner(corners, indices[i + 1])});
            }
        }
    }
    return triangles;
}

std::vector<ObjTriangle> readObj(const std::string& path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("Unable to open obj file: " + path);
    }
    std::ostringstream text;
    text << input.rdbuf();
    return readObjText(text.str());
}
