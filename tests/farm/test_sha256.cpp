#include <catch2/catch_test_macros.hpp>

#include "farm/sha256.h"

TEST_CASE("SHA-256 of abc is the RFC 06 example hash", "[sha256]") {
    REQUIRE(sha256Hex("abc") ==
            "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
}

TEST_CASE("SHA-256 of an empty file is the RFC 06 empty hash", "[sha256]") {
    REQUIRE(sha256Hex("") ==
            "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
}
