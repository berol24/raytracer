#include "worker/worker.h"

#include <chrono>
#include <iostream>
#include <map>
#include <stdexcept>
#include <thread>

#include "geometry/ray.h"
#include "protocol/messages.h"
#include "render/camera.h"
#include "render/tile.h"
#include "scene/scene.h"

Worker::Worker(const WorkerOptions& options) : _options(options) {}

void Worker::run(const std::atomic<bool>& stop) {
    std::string address = _options.host + ":" + std::to_string(_options.port);
    say(_options.login + " (" + _options.group + "): waiting for the controller at " + address);
    while (!stop) {
        std::unique_ptr<Connection> connection = Connection::open(_options.host, _options.port);
        if (connection) {
            say("Connected to the controller at " + address);
            serve(*connection);
            if (!stop) {
                say("Lost the controller: waiting for the next one");
            }
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

void Worker::serve(Connection& connection) {
    if (!connection.sendMessage(helloJson(_options.group, _options.login))) {
        return;
    }

    std::string json;
    // The gateway may hold the connection: wait for welcome while it stays open.
    if (!connection.readMessage(json, NEVER)) {
        return;
    }
    std::string type;
    if (!messageType(json, type)) {
        return;
    }
    if (type == "error") {
        std::string reason;
        parseError(json, reason);
        say("Controller error: " + reason);
        return;
    }
    std::string id;
    if (type != "welcome" || !parseWelcome(json, id)) {
        return;
    }

    if (!connection.readMessage(json, NEVER) || !messageType(json, type) || type != "scene") {
        return;
    }
    SceneMessage packed;
    if (!parseScene(json, packed)) {
        return;
    }
    std::map<std::string, std::string> files;
    for (const SceneFile& file : packed.files) {
        files[file.path] = file.bytes;
    }
    SceneData data{0, 0, Camera(Vector(0, 0, 0), Vector(0, 0, 1), 1), Scene(Vector(0, 0, 1))};
    try {
        data = readSceneText(packed.scene, files);
    } catch (const std::exception&) {
        return;
    }

    bool outstanding = false;
    Task current;
    while (true) {
        if (!outstanding) {
            if (!connection.sendMessage(readyJson())) {
                return;
            }
        }
        Deadline deadline = outstanding ? NEVER : Clock::now() + std::chrono::seconds(1);
        if (!connection.readMessage(json, deadline)) {
            if (!outstanding && Clock::now() >= deadline) {
                continue;
            }
            return;
        }
        if (!messageType(json, type)) {
            return;
        }
        if (type == "idle") {
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
            continue;
        }
        if (type == "done") {
            return;
        }
        if (type == "task") {
            Task task;
            if (!parseTask(json, task)) {
                return;
            }
            if (outstanding) {
                connection.sendMessage(taskErrorJson(task.id, "busy"));
                continue;
            }
            outstanding = true;
            current = task;
            std::vector<unsigned char> pixels =
                renderTile(data, task.x, task.y, task.width, task.height);
            if (!connection.sendMessage(resultJson(task.id, task.width, task.height, pixels))) {
                return;
            }
            outstanding = false;
            say("Tile " + task.id + ", " + std::to_string(task.width) + "×" +
                std::to_string(task.height) + " at " + std::to_string(task.x) + "," +
                std::to_string(task.y));
            continue;
        }
        return;
    }
}

void Worker::say(const std::string& text) const {
    if (!_options.quiet) {
        std::cout << text << std::endl;
    }
}
