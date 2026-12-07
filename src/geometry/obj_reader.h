#pragma once

#include <string>
#include <vector>

#include "math/vector.h"

struct ObjTriangle {
    Vector a;
    Vector b;
    Vector c;
};

std::vector<ObjTriangle> readObj(const std::string& path);
