#include "farm/farm_main.h"

#include <atomic>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

#include "controller/controller.h"
#include "worker/worker.h"

namespace {

const char* USAGE = R"(Usage:
  raytracer controller --scene scenes/set-1/set.json --port 24600
  raytracer worker --controller <host:port> --group <name> --login <login>
  raytracer demo [--workers 4] [--scene scenes/set-1/set.json]
)";

class UsageError : public std::runtime_error {
public:
    explicit UsageError(const std::string& what) : std::runtime_error(what) {}
};

class Options {
public:
    Options(int argc, char* argv[]) {
        for (int i = 2; i < argc; i += 2) {
            std::string name = argv[i];
            if (name.rfind("--", 0) != 0 || i + 1 >= argc) {
                throw UsageError("expected --name value, got " + name);
            }
            _values[name.substr(2)] = argv[i + 1];
        }
    }

    std::string text(const std::string& name, const std::string& fallback) {
        auto found = _values.find(name);
        if (found == _values.end()) {
            return fallback;
        }
        std::string value = found->second;
        _values.erase(found);
        return value;
    }

    int number(const std::string& name, int fallback) {
        std::string value = text(name, std::to_string(fallback));
        try {
            std::size_t used = 0;
            int parsed = std::stoi(value, &used);
            if (used == value.size() && parsed >= 0) {
                return parsed;
            }
        } catch (const std::exception&) {
        }
        throw UsageError("--" + name + " needs a whole number, not \"" + value + "\"");
    }

    void checkAllUsed() const {
        if (!_values.empty()) {
            throw UsageError("unknown option --" + _values.begin()->first);
        }
    }

private:
    std::map<std::string, std::string> _values;
};

int runController(Options& options) {
    ControllerOptions settings;
    settings.scene = options.text("scene", "scenes/set-1/set.json");
    settings.port = options.number("port", 24600);
    settings.timeoutSeconds = options.number("timeout", 20);
    options.checkAllUsed();
    try {
        Controller(settings).run();
    } catch (const std::exception& error) {
        std::cerr << "error scene " << error.what() << std::endl;
        return 1;
    }
    return 0;
}

int runWorker(Options& options) {
    std::string address = options.text("controller", "");
    WorkerOptions settings;
    settings.group = options.text("group", "");
    settings.login = options.text("login", "");
    options.checkAllUsed();

    std::size_t colon = address.rfind(':');
    if (colon == std::string::npos || colon == 0) {
        throw UsageError("give the controller's address: CONTROLLER=<host:port>");
    }
    settings.host = address.substr(0, colon);
    try {
        settings.port = std::stoi(address.substr(colon + 1));
    } catch (const std::exception&) {
        throw UsageError("the controller's port isn't a number: " + address);
    }
    if (settings.group.empty()) {
        throw UsageError("give your group's name: GROUP=<name>");
    }
    if (settings.login.empty()) {
        throw UsageError("give your GitHub login: LOGIN=<login>");
    }

    std::atomic<bool> stop(false);
    Worker(settings).run(stop);
    return 0;
}

int runDemo(Options& options) {
    int count = options.number("workers", 4);
    ControllerOptions settings;
    settings.scene = options.text("scene", "scenes/set-1/set.json");
    settings.port = 0;
    settings.timeoutSeconds = options.number("timeout", 20);
    options.checkAllUsed();

    std::atomic<bool> stop(false);
    std::vector<std::thread> workers;
    {
        Controller controller(settings);
        for (int i = 1; i <= count; i++) {
            WorkerOptions worker;
            worker.host = "127.0.0.1";
            worker.port = controller.port();
            worker.group = "demo";
            worker.login = "worker-" + std::to_string(i);
            worker.quiet = true;
            workers.emplace_back([worker, &stop]() { Worker(worker).run(stop); });
        }
        controller.run();
        stop = true;
    }
    for (std::thread& worker : workers) {
        worker.join();
    }
    return 0;
}

} // namespace

int runFarm(int argc, char* argv[]) {
    std::string mode = argc >= 2 ? argv[1] : "";
    try {
        Options options(argc, argv);
        if (mode == "controller") {
            return runController(options);
        }
        if (mode == "worker") {
            return runWorker(options);
        }
        if (mode == "demo") {
            return runDemo(options);
        }
        std::cerr << USAGE;
        return 2;
    } catch (const UsageError& error) {
        std::cerr << "Error: " << error.what() << "\n\n" << USAGE;
        return 2;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << std::endl;
        return 1;
    }
}
