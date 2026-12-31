#pragma once

#include <string>
#include <vector>

// RFC 03 and 04: every message is JSON with a string field "type".
// On the wire it is a 4-byte big-endian length, then that many bytes of UTF-8.

struct Hello {
    int version = 0;
    std::string group;
    std::string login;
};

struct Task {
    std::string id;
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;
};

struct Result {
    std::string id;
    int width = 0;
    int height = 0;
    std::vector<unsigned char> pixels;
};

struct SceneFile {
    std::string path;
    std::string bytes;
};

struct SceneMessage {
    std::string scene;
    std::vector<SceneFile> files;
};

const std::size_t MAX_MESSAGE_BYTES = 64 * 1024 * 1024;

std::string frameMessage(const std::string& json);
bool readFrameLength(const unsigned char prefix[4], std::size_t& length);

std::string helloJson(const std::string& group, const std::string& login);
std::string welcomeJson(const std::string& id);
std::string errorJson(const std::string& reason);
std::string readyJson();
std::string idleJson();
std::string doneJson();
std::string taskJson(const Task& task);
std::string resultJson(const std::string& id, int width, int height,
                       const std::vector<unsigned char>& pixels);
std::string taskErrorJson(const std::string& id, const std::string& reason);
std::string sceneJson(const SceneMessage& scene);

bool messageType(const std::string& json, std::string& type);
bool parseHello(const std::string& json, Hello& hello);
bool parseWelcome(const std::string& json, std::string& id);
bool parseError(const std::string& json, std::string& reason);
bool parseTask(const std::string& json, Task& task);
bool parseResult(const std::string& json, Result& result);
bool parseTaskError(const std::string& json, std::string& id, std::string& reason);
bool parseScene(const std::string& json, SceneMessage& scene);

std::string encodeBase64(const std::vector<unsigned char>& bytes);
std::string encodeBase64(const std::string& text);
std::vector<unsigned char> decodeBase64(const std::string& text);
