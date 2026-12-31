#include "protocol/messages.h"

#include <stdexcept>

#include <nlohmann/json.hpp>

using nlohmann::json;

namespace {

json parseObject(const std::string& text) {
    json value = json::parse(text, nullptr, false);
    if (value.is_discarded() || !value.is_object() || !value.contains("type") ||
        !value["type"].is_string()) {
        return json();
    }
    return value;
}

bool wholeNumber(const json& value, int& out) {
    if (!value.is_number_integer()) {
        return false;
    }
    long long number = value.get<long long>();
    if (number < 0 || number > 2147483647LL) {
        return false;
    }
    out = static_cast<int>(number);
    return true;
}

const char* BASE64 =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

int base64Value(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c - 'A';
    }
    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 26;
    }
    if (c >= '0' && c <= '9') {
        return c - '0' + 52;
    }
    if (c == '+') {
        return 62;
    }
    if (c == '/') {
        return 63;
    }
    return -1;
}

} // namespace

std::string frameMessage(const std::string& json) {
    std::size_t size = json.size();
    std::string framed(4 + size, '\0');
    framed[0] = static_cast<char>((size >> 24) & 0xff);
    framed[1] = static_cast<char>((size >> 16) & 0xff);
    framed[2] = static_cast<char>((size >> 8) & 0xff);
    framed[3] = static_cast<char>(size & 0xff);
    framed.replace(4, size, json);
    return framed;
}

bool readFrameLength(const unsigned char prefix[4], std::size_t& length) {
    length = (static_cast<std::size_t>(prefix[0]) << 24) |
             (static_cast<std::size_t>(prefix[1]) << 16) |
             (static_cast<std::size_t>(prefix[2]) << 8) |
             static_cast<std::size_t>(prefix[3]);
    return length > 0 && length <= MAX_MESSAGE_BYTES;
}

std::string helloJson(const std::string& group, const std::string& login) {
    return json{{"type", "hello"}, {"version", 1}, {"group", group}, {"login", login}}.dump();
}

std::string welcomeJson(const std::string& id) {
    return json{{"type", "welcome"}, {"id", id}}.dump();
}

std::string errorJson(const std::string& reason) {
    return json{{"type", "error"}, {"reason", reason}}.dump();
}

std::string readyJson() {
    return json{{"type", "ready"}}.dump();
}

std::string idleJson() {
    return json{{"type", "idle"}}.dump();
}

std::string doneJson() {
    return json{{"type", "done"}}.dump();
}

std::string taskJson(const Task& task) {
    return json{{"type", "task"},
                {"id", task.id},
                {"x", task.x},
                {"y", task.y},
                {"width", task.width},
                {"height", task.height}}
        .dump();
}

std::string resultJson(const std::string& id, int width, int height,
                       const std::vector<unsigned char>& pixels) {
    return json{{"type", "result"},
                {"id", id},
                {"width", width},
                {"height", height},
                {"pixels", encodeBase64(pixels)}}
        .dump();
}

std::string taskErrorJson(const std::string& id, const std::string& reason) {
    return json{{"type", "task-error"}, {"id", id}, {"reason", reason}}.dump();
}

std::string sceneJson(const SceneMessage& scene) {
    json files = json::array();
    for (const SceneFile& file : scene.files) {
        files.push_back({{"path", file.path}, {"bytes", encodeBase64(file.bytes)}});
    }
    json document = json::parse(scene.scene);
    return json{{"type", "scene"}, {"scene", document}, {"files", files}}.dump();
}

bool messageType(const std::string& text, std::string& type) {
    json value = parseObject(text);
    if (value.is_null()) {
        return false;
    }
    type = value["type"].get<std::string>();
    return true;
}

bool parseHello(const std::string& text, Hello& hello) {
    json value = parseObject(text);
    if (value.is_null() || value["type"] != "hello") {
        return false;
    }
    if (!value.contains("version") || !value["version"].is_number_integer() ||
        value["version"].get<int>() != 1) {
        return false;
    }
    if (!value.contains("group") || !value["group"].is_string() ||
        !value.contains("login") || !value["login"].is_string()) {
        return false;
    }
    hello.version = 1;
    hello.group = value["group"].get<std::string>();
    hello.login = value["login"].get<std::string>();
    return !hello.group.empty() && !hello.login.empty();
}

bool parseWelcome(const std::string& text, std::string& id) {
    json value = parseObject(text);
    if (value.is_null() || value["type"] != "welcome" || !value.contains("id") ||
        !value["id"].is_string()) {
        return false;
    }
    id = value["id"].get<std::string>();
    return !id.empty();
}

bool parseError(const std::string& text, std::string& reason) {
    json value = parseObject(text);
    if (value.is_null() || value["type"] != "error" || !value.contains("reason") ||
        !value["reason"].is_string()) {
        return false;
    }
    reason = value["reason"].get<std::string>();
    return !reason.empty();
}

bool parseTask(const std::string& text, Task& task) {
    json value = parseObject(text);
    if (value.is_null() || value["type"] != "task" || !value.contains("id") ||
        !value["id"].is_string()) {
        return false;
    }
    task.id = value["id"].get<std::string>();
    if (task.id.empty() || !wholeNumber(value["x"], task.x) ||
        !wholeNumber(value["y"], task.y) || !wholeNumber(value["width"], task.width) ||
        !wholeNumber(value["height"], task.height)) {
        return false;
    }
    return task.width >= 1 && task.height >= 1;
}

bool parseResult(const std::string& text, Result& result) {
    json value = parseObject(text);
    if (value.is_null() || value["type"] != "result" || !value.contains("id") ||
        !value["id"].is_string() || !value.contains("pixels") || !value["pixels"].is_string()) {
        return false;
    }
    result.id = value["id"].get<std::string>();
    if (result.id.empty() || !wholeNumber(value["width"], result.width) ||
        !wholeNumber(value["height"], result.height) || result.width < 1 || result.height < 1) {
        return false;
    }
    result.pixels = decodeBase64(value["pixels"].get<std::string>());
    std::size_t expected =
        static_cast<std::size_t>(result.width) * static_cast<std::size_t>(result.height) * 3;
    return result.pixels.size() == expected;
}

bool parseTaskError(const std::string& text, std::string& id, std::string& reason) {
    json value = parseObject(text);
    if (value.is_null() || value["type"] != "task-error" || !value.contains("id") ||
        !value["id"].is_string() || !value.contains("reason") || !value["reason"].is_string()) {
        return false;
    }
    id = value["id"].get<std::string>();
    reason = value["reason"].get<std::string>();
    return !id.empty() && !reason.empty();
}

bool parseScene(const std::string& text, SceneMessage& scene) {
    json value = parseObject(text);
    if (value.is_null() || value["type"] != "scene" || !value.contains("scene") ||
        !value.contains("files") || !value["files"].is_array()) {
        return false;
    }
    if (value["scene"].is_object()) {
        scene.scene = value["scene"].dump();
    } else if (value["scene"].is_string()) {
        std::vector<unsigned char> sceneBytes = decodeBase64(value["scene"].get<std::string>());
        scene.scene.assign(sceneBytes.begin(), sceneBytes.end());
    } else {
        return false;
    }
    scene.files.clear();
    for (const json& file : value["files"]) {
        if (!file.is_object() || !file.contains("path") || !file["path"].is_string() ||
            !file.contains("bytes") || !file["bytes"].is_string()) {
            return false;
        }
        SceneFile item;
        item.path = file["path"].get<std::string>();
        std::vector<unsigned char> bytes = decodeBase64(file["bytes"].get<std::string>());
        item.bytes.assign(bytes.begin(), bytes.end());
        scene.files.push_back(item);
    }
    return !scene.scene.empty();
}

std::string encodeBase64(const std::vector<unsigned char>& bytes) {
    std::string text;
    text.reserve(((bytes.size() + 2) / 3) * 4);
    std::size_t i = 0;
    while (i + 2 < bytes.size()) {
        unsigned n = (bytes[i] << 16) | (bytes[i + 1] << 8) | bytes[i + 2];
        text.push_back(BASE64[(n >> 18) & 63]);
        text.push_back(BASE64[(n >> 12) & 63]);
        text.push_back(BASE64[(n >> 6) & 63]);
        text.push_back(BASE64[n & 63]);
        i += 3;
    }
    if (i < bytes.size()) {
        unsigned n = bytes[i] << 16;
        if (i + 1 < bytes.size()) {
            n |= bytes[i + 1] << 8;
        }
        text.push_back(BASE64[(n >> 18) & 63]);
        text.push_back(BASE64[(n >> 12) & 63]);
        text.push_back(i + 1 < bytes.size() ? BASE64[(n >> 6) & 63] : '=');
        text.push_back('=');
    }
    return text;
}

std::string encodeBase64(const std::string& text) {
    return encodeBase64(std::vector<unsigned char>(text.begin(), text.end()));
}

std::vector<unsigned char> decodeBase64(const std::string& text) {
    std::vector<unsigned char> bytes;
    int value = 0;
    int bits = -8;
    for (char c : text) {
        if (c == '=' || c == '\n' || c == '\r') {
            continue;
        }
        int digit = base64Value(c);
        if (digit < 0) {
            return {};
        }
        value = (value << 6) | digit;
        bits += 6;
        if (bits >= 0) {
            bytes.push_back(static_cast<unsigned char>((value >> bits) & 0xff));
            bits -= 8;
        }
    }
    return bytes;
}
