#include <catch2/catch_test_macros.hpp>

#include <atomic>
#include <filesystem>
#include <fstream>
#include <memory>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#include "controller/controller.h"
#include "farm/picture.h"
#include "net/connection.h"
#include "protocol/messages.h"
#include "worker/worker.h"

namespace {

std::string skyScene() {
    return (std::filesystem::path(__FILE__).parent_path() / "fixtures" / "sky.json").string();
}

ControllerOptions quickRender() {
    ControllerOptions options;
    options.scene = skyScene();
    options.port = 0;
    options.timeoutSeconds = 1;
    return options;
}

WorkerOptions quietWorker(int port, const std::string& login) {
    WorkerOptions options;
    options.host = "127.0.0.1";
    options.port = port;
    options.group = "test";
    options.login = login;
    options.quiet = true;
    return options;
}

bool isSky(const std::string& folder) {
    Picture result = Picture::load(folder + "/image.png");
    if (result.width() != 128 || result.height() != 64) {
        return false;
    }
    std::vector<unsigned char> pixels = result.copy(0, 0, 128, 64);
    for (std::size_t i = 0; i < pixels.size(); i += 3) {
        if (pixels[i] != 114 || pixels[i + 1] != 158 || pixels[i + 2] != 216) {
            return false;
        }
    }
    return std::filesystem::exists(folder + "/report.json");
}

} // namespace

TEST_CASE("Three workers render every tile, and the sky comes back whole", "[farm]") {
    auto controller = std::make_unique<Controller>(quickRender());
    std::atomic<bool> stop(false);
    std::vector<std::thread> workers;
    for (int i = 0; i < 3; i++) {
        WorkerOptions options = quietWorker(controller->port(), "worker-" + std::to_string(i));
        workers.emplace_back([options, &stop] { Worker(options).run(stop); });
    }
    std::string folder = controller->run();
    stop = true;
    controller.reset();
    for (std::thread& worker : workers) {
        worker.join();
    }
    REQUIRE(isSky(folder));
}

TEST_CASE("The tile of a worker that goes silent goes to another worker", "[farm]") {
    auto controller = std::make_unique<Controller>(quickRender());
    std::string folder;
    std::thread render([&] { folder = controller->run(); });

    std::unique_ptr<Connection> silent = Connection::open("127.0.0.1", controller->port());
    REQUIRE(silent);
    REQUIRE(silent->sendMessage(helloJson("test", "silent")));
    std::string json;
    REQUIRE(silent->readMessage(json, Clock::now() + std::chrono::seconds(5)));
    std::string id;
    REQUIRE(parseWelcome(json, id));
    REQUIRE(silent->readMessage(json, Clock::now() + std::chrono::seconds(5)));
    SceneMessage scene;
    REQUIRE(parseScene(json, scene));
    REQUIRE(silent->sendMessage(readyJson()));
    REQUIRE(silent->readMessage(json, Clock::now() + std::chrono::seconds(5)));
    Task task;
    REQUIRE(parseTask(json, task));

    std::atomic<bool> stop(false);
    WorkerOptions options = quietWorker(controller->port(), "steady");
    std::thread worker([options, &stop] { Worker(options).run(stop); });
    render.join();
    stop = true;
    controller.reset();
    worker.join();
    REQUIRE(isSky(folder));
}

TEST_CASE("The tile of a worker that crashes goes to another worker", "[farm]") {
    auto controller = std::make_unique<Controller>(quickRender());
    std::string folder;
    std::thread render([&] { folder = controller->run(); });

    std::unique_ptr<Connection> crashed = Connection::open("127.0.0.1", controller->port());
    REQUIRE(crashed);
    REQUIRE(crashed->sendMessage(helloJson("test", "crashed")));
    std::string json;
    REQUIRE(crashed->readMessage(json, Clock::now() + std::chrono::seconds(5)));
    std::string id;
    REQUIRE(parseWelcome(json, id));
    REQUIRE(crashed->readMessage(json, Clock::now() + std::chrono::seconds(5)));
    SceneMessage scene;
    REQUIRE(parseScene(json, scene));
    REQUIRE(crashed->sendMessage(readyJson()));
    REQUIRE(crashed->readMessage(json, Clock::now() + std::chrono::seconds(5)));
    Task task;
    REQUIRE(parseTask(json, task));
    crashed.reset();

    std::atomic<bool> stop(false);
    WorkerOptions options = quietWorker(controller->port(), "steady");
    std::thread worker([options, &stop] { Worker(options).run(stop); });
    render.join();
    stop = true;
    controller.reset();
    worker.join();
    REQUIRE(isSky(folder));
}

TEST_CASE("A worker that comes back after a crash is given work again", "[farm]") {
    auto controller = std::make_unique<Controller>(quickRender());
    std::string folder;
    std::thread render([&] { folder = controller->run(); });

    std::unique_ptr<Connection> crashed = Connection::open("127.0.0.1", controller->port());
    REQUIRE(crashed);
    REQUIRE(crashed->sendMessage(helloJson("test", "back")));
    std::string json;
    REQUIRE(crashed->readMessage(json, Clock::now() + std::chrono::seconds(5)));
    std::string id;
    REQUIRE(parseWelcome(json, id));
    REQUIRE(crashed->readMessage(json, Clock::now() + std::chrono::seconds(5)));
    SceneMessage scene;
    REQUIRE(parseScene(json, scene));
    REQUIRE(crashed->sendMessage(readyJson()));
    REQUIRE(crashed->readMessage(json, Clock::now() + std::chrono::seconds(5)));
    Task task;
    REQUIRE(parseTask(json, task));
    crashed.reset();

    std::atomic<bool> stop(false);
    WorkerOptions options = quietWorker(controller->port(), "back");
    std::thread worker([options, &stop] { Worker(options).run(stop); });
    render.join();
    stop = true;
    controller.reset();
    worker.join();
    REQUIRE(isSky(folder));

    std::ifstream input(folder + "/report.json");
    REQUIRE(input);
    std::ostringstream text;
    text << input.rdbuf();
    std::string report = text.str();
    REQUIRE(report.find("\"login\": \"back\"") != std::string::npos);
    REQUIRE(report.find("\"kept_count\": 0") != std::string::npos);
    REQUIRE(report.find("\"kept_count\": 2") != std::string::npos);
}
