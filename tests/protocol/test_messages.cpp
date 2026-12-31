#include <catch2/catch_test_macros.hpp>

#include <string>
#include <vector>

#include "protocol/messages.h"

TEST_CASE("a hello is length-prefixed JSON, version 1", "[messages]") {
    std::string json = helloJson("rayban", "alice");
    REQUIRE(json.find("\"type\":\"hello\"") != std::string::npos);
    REQUIRE(json.find("\"version\":1") != std::string::npos);
    REQUIRE(json.find("\"group\":\"rayban\"") != std::string::npos);
    REQUIRE(json.find("\"login\":\"alice\"") != std::string::npos);

    Hello hello;
    REQUIRE(parseHello(json, hello));
    REQUIRE(hello.group == "rayban");
    REQUIRE(hello.login == "alice");
    REQUIRE(hello.version == 1);
}

TEST_CASE("a hello with an empty name, or another version, is refused", "[messages]") {
    Hello hello;
    REQUIRE_FALSE(parseHello(helloJson("", "alice"), hello));
    REQUIRE_FALSE(parseHello(helloJson("rayban", ""), hello));
    REQUIRE_FALSE(parseHello("{\"type\":\"hello\",\"version\":2,\"group\":\"rayban\",\"login\":\"alice\"}", hello));
    REQUIRE_FALSE(parseHello("{\"type\":\"welcome\",\"id\":\"7\"}", hello));
}

TEST_CASE("the RFC hello example is 68 bytes, so its length prefix is 00 00 00 44", "[messages]") {
    const std::string json =
        "{\"type\": \"hello\", \"version\": 1, \"group\": \"rayban\", \"login\": \"alice\"}";
    REQUIRE(json.size() == 68);
    std::string framed = frameMessage(json);
    REQUIRE(framed.size() == 72);
    REQUIRE(static_cast<unsigned char>(framed[0]) == 0);
    REQUIRE(static_cast<unsigned char>(framed[1]) == 0);
    REQUIRE(static_cast<unsigned char>(framed[2]) == 0);
    REQUIRE(static_cast<unsigned char>(framed[3]) == 0x44);
    REQUIRE(framed.substr(4) == json);
}

TEST_CASE("a task names a rectangle of the whole image", "[messages]") {
    Task task{"t-0001", 1280, 0, 64, 64};
    std::string json = taskJson(task);
    Task parsed;
    REQUIRE(parseTask(json, parsed));
    REQUIRE(parsed.id == "t-0001");
    REQUIRE(parsed.x == 1280);
    REQUIRE(parsed.y == 0);
    REQUIRE(parsed.width == 64);
    REQUIRE(parsed.height == 64);
}

TEST_CASE("a result carries width times height times 3 bytes", "[messages]") {
    std::vector<unsigned char> pixels(64 * 64 * 3, 114);
    std::string json = resultJson("t-0001", 64, 64, pixels);
    Result result;
    REQUIRE(parseResult(json, result));
    REQUIRE(result.id == "t-0001");
    REQUIRE(result.width == 64);
    REQUIRE(result.height == 64);
    REQUIRE(result.pixels == pixels);
}

TEST_CASE("base64 round-trips the bytes of a tile", "[messages]") {
    std::vector<unsigned char> bytes{0, 1, 2, 255, 128};
    REQUIRE(decodeBase64(encodeBase64(bytes)) == bytes);
}

TEST_CASE("a scene message carries the scene as a JSON object", "[messages]") {
    SceneMessage message;
    message.scene = "{\"image\":{\"width\":128,\"height\":64}}";
    message.files.push_back(SceneFile{"models/cube.obj", "v 0 0 0\n"});

    std::string json = sceneJson(message);

    REQUIRE(json.find("\"scene\":{") != std::string::npos);
    REQUIRE(json.find("\"scene\":\"") == std::string::npos);
    REQUIRE(json.find("\"width\":128") != std::string::npos);
    REQUIRE(json.find("\"path\":\"models/cube.obj\"") != std::string::npos);
}

TEST_CASE("parseScene reads a scene object and its files", "[messages]") {
    std::string json =
        "{\"type\":\"scene\",\"scene\":{\"image\":{\"width\":2,\"height\":1}},"
        "\"files\":[{\"path\":\"models/cube.obj\",\"bytes\":\"" +
        encodeBase64(std::string("v 0 0 0\n")) + "\"}]}";

    SceneMessage parsed;
    REQUIRE(parseScene(json, parsed));
    REQUIRE(parsed.scene.find("\"width\":2") != std::string::npos);
    REQUIRE(parsed.files.size() == 1);
    REQUIRE(parsed.files[0].path == "models/cube.obj");
    REQUIRE(parsed.files[0].bytes == "v 0 0 0\n");
}

TEST_CASE("parseScene still reads a scene sent as base64", "[messages]") {
    std::string sceneText = "{\"image\":{\"width\":2,\"height\":1}}";
    std::string json = "{\"type\":\"scene\",\"scene\":\"" + encodeBase64(sceneText) +
                       "\",\"files\":[]}";

    SceneMessage parsed;
    REQUIRE(parseScene(json, parsed));
    REQUIRE(parsed.scene == sceneText);
    REQUIRE(parsed.files.empty());
}
