#include "geometry/obj_reader.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

int vertexIndex(const std::string& token) {
    std::size_t slash = token.find('/');
    return std::stoi(token.substr(0, slash));
}

Vector corner(const std::vector<Vector>& corners, int index) {
    return corners[static_cast<std::size_t>(index - 1)];
}

}

std::vector<ObjTriangle> readObj(const std::string& path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("Unable to open obj file: " + path);
    }

    std::vector<Vector> corners;
    std::vector<ObjTriangle> triangles;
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
                indices.push_back(vertexIndex(token));
            }
            if (indices.size() == 3) {
                triangles.push_back(ObjTriangle{
                    corner(corners, indices[0]),
                    corner(corners, indices[1]),
                    corner(corners, indices[2])});
            } else if (indices.size() == 4) {
                triangles.push_back(ObjTriangle{
                    corner(corners, indices[0]),
                    corner(corners, indices[1]),
                    corner(corners, indices[2])});
                triangles.push_back(ObjTriangle{
                    corner(corners, indices[0]),
                    corner(corners, indices[2]),
                    corner(corners, indices[3])});
            }
        }
    }
    return triangles;
}
