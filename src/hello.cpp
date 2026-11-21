#include "raytracer/hello.hpp"

#include <string>

std::string raytracer::greet(std::string_view name) {
    return "Hello, " + std::string(name) + "!";
}
