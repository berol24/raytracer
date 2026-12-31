#pragma once

#include <string>

// SHA-256 of the bytes, as 64 lowercase hex digits.
std::string sha256Hex(const std::string& bytes);
