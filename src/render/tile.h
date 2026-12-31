#pragma once

#include <vector>

#include "scene/scene_reader.h"

// Renders one rectangle of the whole image. column and row are those of the
// whole image, as RFC 02 asks. Bytes are already clamped and truncated.
std::vector<unsigned char> renderTile(const SceneData& data, int x, int y, int width, int height);
