#include "controller/controller.h"

#include <algorithm>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <map>
#include <sstream>
#include <stdexcept>
#include <thread>

#include <nlohmann/json.hpp>

#include "farm/sha256.h"

namespace {

const std::chrono::seconds HELLO_TIME(10);

std::string utcStamp(std::time_t now, const char* format) {
    std::tm utc{};
    gmtime_r(&now, &utc);
    char text[32];
    std::strftime(text, sizeof text, format, &utc);
    return text;
}

std::string readFile(const std::string& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw std::runtime_error("Unable to open " + path);
    }
    std::ostringstream text;
    text << input.rdbuf();
    return text.str();
}

std::string quoteText(const std::string& text) {
    std::string result = "\"";
    for (char c : text) {
        if (c == '"' || c == '\\') {
            result += '\\';
        }
        result += c;
    }
    return result + "\"";
}

std::string taskId(int index) {
    std::ostringstream text;
    text << "t-" << std::setw(4) << std::setfill('0') << (index + 1);
    return text.str();
}

std::string workerId(int index) {
    std::ostringstream text;
    text << "w-" << std::setw(4) << std::setfill('0') << index;
    return text.str();
}

} // namespace

Controller::Controller(const ControllerOptions& options)
    : _options(options),
      _data(readScene(options.scene)),
      _result(_data.width, _data.height),
      _listener(options.port) {
    std::time_t now = std::time(nullptr);
    _startedAt = utcStamp(now, "%Y-%m-%dT%H:%M:%SZ");
    _folderName = utcStamp(now, "%Y%m%dT%H%M%SZ");
    _started = std::chrono::steady_clock::now();

    auto loadStart = _started;
    _sceneBytes = readFile(options.scene);
    _packed.scene = _sceneBytes;

    std::filesystem::path folder = std::filesystem::path(options.scene).parent_path();
    nlohmann::json document = nlohmann::json::parse(_sceneBytes);
    std::map<std::string, bool> seen;
    for (const auto& object : document.at("objects")) {
        if (object.at("type") == "mesh") {
            std::string path = object.at("obj").get<std::string>();
            if (seen[path]) {
                continue;
            }
            seen[path] = true;
            std::string bytes = readFile((folder / path).string());
            _fileBytes.push_back({path, bytes});
            _packed.files.push_back({path, bytes});
        }
    }

    std::vector<Tile> tiles = splitIntoSquares(_data.width, _data.height, 64);
    for (const Tile& tile : tiles) {
        TaskRecord record;
        record.tile = tile;
        record.id = taskId(tile.id);
        _tasks.push_back(record);
    }

    std::string packed = sceneJson(_packed);
    if (packed.size() > MAX_MESSAGE_BYTES) {
        throw std::runtime_error("scene message is over 64 MiB");
    }
    _loadMs = nowMs();
    (void)loadStart;
}

int Controller::port() const { return _listener.port(); }

int Controller::nowMs() const {
    return static_cast<int>(
        std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() -
                                                              _started)
            .count());
}

int Controller::nextWaiting() {
    for (std::size_t i = 0; i < _tasks.size(); i++) {
        if (!_tasks[i].kept && _tasks[i].assigned < 0) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool Controller::allKept() const {
    for (const TaskRecord& task : _tasks) {
        if (!task.kept) {
            return false;
        }
    }
    return true;
}

std::string Controller::run() {
    _console.line("Listening on port " + std::to_string(port()) + ", for workers started with " +
                  "make worker CONTROLLER=<this machine's address>:" + std::to_string(port()) +
                  " GROUP=<group> LOGIN=<login>");

    auto renderStart = std::chrono::steady_clock::now();
    std::vector<std::thread> threads;
    while (!_finished) {
        std::unique_ptr<Connection> connection = _listener.accept(200);
        if (connection && !_finished) {
            threads.emplace_back(
                [this, c = std::move(connection)]() mutable { serve(std::move(c)); });
        }
        std::lock_guard<std::mutex> lock(_mutex);
        if (allKept()) {
            _finished = true;
        }
    }
    int renderMs = static_cast<int>(
        std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() -
                                                              renderStart)
            .count());

    {
        std::lock_guard<std::mutex> lock(_mutex);
        for (Connection* connection : _open) {
            connection->shutdown();
        }
    }
    for (std::thread& thread : threads) {
        thread.join();
    }
    _console.finish();
    std::string folder = save();
    (void)renderMs;
    return folder;
}

void Controller::serve(std::unique_ptr<Connection> connection) {
    {
        std::lock_guard<std::mutex> lock(_mutex);
        _open.push_back(connection.get());
    }

    std::string json;
    Hello hello;
    if (!connection->readMessage(json, Clock::now() + HELLO_TIME) || !parseHello(json, hello)) {
        std::string type;
        if (messageType(json, type) && type == "hello") {
            connection->sendMessage(errorJson("unsupported hello"));
        }
        std::lock_guard<std::mutex> lock(_mutex);
        _open.erase(std::find(_open.begin(), _open.end(), connection.get()));
        return;
    }

    int workerIndex = 0;
    std::string id;
    {
        std::lock_guard<std::mutex> lock(_mutex);
        id = workerId(_nextWorker++);
        WorkerRecord worker;
        worker.id = id;
        worker.group = hello.group;
        worker.login = hello.login;
        worker.joinedMs = nowMs();
        worker.lastMessageMs = worker.joinedMs;
        workerIndex = static_cast<int>(_workers.size());
        _workers.push_back(worker);
    }
    if (!connection->sendMessage(welcomeJson(id)) || !connection->sendMessage(sceneJson(_packed))) {
        std::lock_guard<std::mutex> lock(_mutex);
        _workers[workerIndex].leftMs = nowMs();
        _workers[workerIndex].leftReason = "disconnect";
        _open.erase(std::find(_open.begin(), _open.end(), connection.get()));
        return;
    }
    _console.line("join " + id + " " + quoteText(hello.group) + " " + quoteText(hello.login));

    int outstanding = -1;
    std::string leftReason = "disconnect";
    while (!_finished) {
        Deadline deadline =
            Clock::now() + std::chrono::seconds(_options.timeoutSeconds);
        if (!connection->readMessage(json, deadline)) {
            leftReason = Clock::now() >= deadline ? "timeout" : "disconnect";
            break;
        }
        {
            std::lock_guard<std::mutex> lock(_mutex);
            _workers[workerIndex].lastMessageMs = nowMs();
        }
        std::string type;
        if (!messageType(json, type)) {
            leftReason = "error";
            break;
        }
        if (type == "ready") {
            if (outstanding >= 0) {
                continue;
            }
            int taskIndex = -1;
            bool done = false;
            {
                std::lock_guard<std::mutex> lock(_mutex);
                if (allKept()) {
                    done = true;
                    _finished = true;
                } else {
                    taskIndex = nextWaiting();
                    if (taskIndex >= 0) {
                        _tasks[taskIndex].assigned = workerIndex;
                        Attempt attempt;
                        attempt.workerId = id;
                        attempt.sentMs = nowMs();
                        _tasks[taskIndex].attempts.push_back(attempt);
                    }
                }
            }
            if (done) {
                connection->sendMessage(doneJson());
                leftReason = "done";
                break;
            }
            if (taskIndex < 0) {
                connection->sendMessage(idleJson());
                continue;
            }
            Task task;
            task.id = _tasks[taskIndex].id;
            task.x = _tasks[taskIndex].tile.x;
            task.y = _tasks[taskIndex].tile.y;
            task.width = _tasks[taskIndex].tile.width;
            task.height = _tasks[taskIndex].tile.height;
            if (!connection->sendMessage(taskJson(task))) {
                leftReason = "disconnect";
                outstanding = taskIndex;
                break;
            }
            outstanding = taskIndex;
            continue;
        }
        if (type == "result") {
            Result result;
            bool formatOk = parseResult(json, result);
            std::lock_guard<std::mutex> lock(_mutex);
            if (outstanding < 0 || !formatOk || result.id != _tasks[outstanding].id ||
                result.width != _tasks[outstanding].tile.width ||
                result.height != _tasks[outstanding].tile.height) {
                if (outstanding >= 0 && !_tasks[outstanding].attempts.empty()) {
                    Attempt& attempt = _tasks[outstanding].attempts.back();
                    attempt.endedMs = nowMs();
                    attempt.outcome = "rejected";
                    _tasks[outstanding].assigned = -1;
                }
                outstanding = -1;
                continue;
            }
            TaskRecord& task = _tasks[outstanding];
            Attempt& attempt = task.attempts.back();
            attempt.endedMs = nowMs();
            if (task.kept) {
                attempt.outcome = "late";
            } else {
                attempt.outcome = "kept";
                task.kept = true;
                task.assigned = -2;
                _result.paste(task.tile.x, task.tile.y, task.tile.width, task.tile.height,
                              result.pixels);
                _workers[workerIndex].keptCount++;
                int kept = 0;
                for (const TaskRecord& item : _tasks) {
                    if (item.kept) {
                        kept++;
                    }
                }
                _console.line("progress " + std::to_string(kept) + "/" +
                              std::to_string(_tasks.size()));
                if (allKept()) {
                    _finished = true;
                }
            }
            outstanding = -1;
            continue;
        }
        if (type == "task-error") {
            std::string taskName;
            std::string reason;
            parseTaskError(json, taskName, reason);
            std::lock_guard<std::mutex> lock(_mutex);
            if (outstanding >= 0) {
                Attempt& attempt = _tasks[outstanding].attempts.back();
                attempt.endedMs = nowMs();
                attempt.outcome = "failed";
                if (!_tasks[outstanding].kept) {
                    _tasks[outstanding].assigned = -1;
                }
            }
            outstanding = -1;
            continue;
        }
        leftReason = "error";
        break;
    }

    {
        std::lock_guard<std::mutex> lock(_mutex);
        if (outstanding >= 0 && !_tasks[outstanding].kept) {
            Attempt& attempt = _tasks[outstanding].attempts.back();
            attempt.endedMs = nowMs();
            attempt.outcome = "lost";
            attempt.lastMessageMs = _workers[workerIndex].lastMessageMs;
            attempt.hasLastMessage = true;
            _tasks[outstanding].assigned = -1;
        } else if (outstanding >= 0 && !_tasks[outstanding].attempts.empty() &&
                   _tasks[outstanding].attempts.back().outcome.empty()) {
            Attempt& attempt = _tasks[outstanding].attempts.back();
            attempt.endedMs = nowMs();
            attempt.outcome = "cancelled";
        }
        if (_finished && leftReason == "disconnect") {
            leftReason = "done";
        }
        _workers[workerIndex].leftMs = nowMs();
        _workers[workerIndex].leftReason = leftReason;
        _open.erase(std::find(_open.begin(), _open.end(), connection.get()));
    }
    _console.line("left " + id + " " + leftReason);
}

std::string Controller::save() {
    auto saveStart = std::chrono::steady_clock::now();
    std::string folder = "runs/" + _folderName;
    int suffix = 2;
    while (std::filesystem::exists(folder)) {
        folder = "runs/" + _folderName + "-" + std::to_string(suffix);
        suffix++;
    }
    std::filesystem::create_directories(folder);

    bool complete = allKept();
    if (complete) {
        _result.save(folder + "/image.png");
    }
    int saveMs = static_cast<int>(
        std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() -
                                                              saveStart)
            .count());
    if (!complete) {
        saveMs = 0;
    }
    int durationMs = nowMs();
    int renderMs = durationMs - _loadMs - saveMs;
    if (renderMs < 0) {
        renderMs = 0;
    }

    int kept = 0, rejected = 0, failed = 0, lost = 0, late = 0, cancelled = 0, attempts = 0;
    for (TaskRecord& task : _tasks) {
        for (Attempt& attempt : task.attempts) {
            if (attempt.outcome.empty()) {
                attempt.outcome = "cancelled";
                attempt.endedMs = nowMs();
            }
            attempts++;
            if (attempt.outcome == "kept") {
                kept++;
            } else if (attempt.outcome == "rejected") {
                rejected++;
            } else if (attempt.outcome == "failed") {
                failed++;
            } else if (attempt.outcome == "lost") {
                lost++;
            } else if (attempt.outcome == "late") {
                late++;
            } else if (attempt.outcome == "cancelled") {
                cancelled++;
            }
        }
    }

    std::ofstream report(folder + "/report.json");
    report << "{\n"
           << "  \"schema_version\": \"1.0\",\n"
           << "  \"status\": \"" << (complete ? "success" : "failed") << "\",\n"
           << "  \"started_at\": \"" << _startedAt << "\",\n"
           << "  \"load_ms\": " << _loadMs << ",\n"
           << "  \"render_ms\": " << renderMs << ",\n"
           << "  \"save_ms\": " << saveMs << ",\n"
           << "  \"duration_ms\": " << (_loadMs + renderMs + saveMs) << ",\n"
           << "  \"scene\": {\n"
           << "    \"file\": " << quoteText(_options.scene) << ",\n"
           << "    \"sha256\": " << quoteText(sha256Hex(_sceneBytes)) << ",\n"
           << "    \"width\": " << _data.width << ",\n"
           << "    \"height\": " << _data.height << ",\n"
           << "    \"files\": [\n";
    for (std::size_t i = 0; i < _fileBytes.size(); i++) {
        report << "      { \"path\": " << quoteText(_fileBytes[i].first)
               << ", \"sha256\": " << quoteText(sha256Hex(_fileBytes[i].second)) << " }"
               << (i + 1 < _fileBytes.size() ? "," : "") << "\n";
    }
    report << "    ]\n  },\n  \"workers\": [\n";
    for (std::size_t i = 0; i < _workers.size(); i++) {
        const WorkerRecord& worker = _workers[i];
        report << "    { \"id\": " << quoteText(worker.id) << ", \"group\": " << quoteText(worker.group)
               << ", \"login\": " << quoteText(worker.login) << ", \"joined_ms\": " << worker.joinedMs
               << ", \"left_ms\": " << worker.leftMs << ", \"left_reason\": "
               << quoteText(worker.leftReason.empty() ? "stopped" : worker.leftReason)
               << ", \"kept_count\": " << worker.keptCount << " }"
               << (i + 1 < _workers.size() ? "," : "") << "\n";
    }
    report << "  ],\n  \"tasks\": [\n";
    std::vector<TaskRecord> ordered = _tasks;
    std::sort(ordered.begin(), ordered.end(), [](const TaskRecord& a, const TaskRecord& b) {
        return a.tile.y != b.tile.y ? a.tile.y < b.tile.y : a.tile.x < b.tile.x;
    });
    for (std::size_t i = 0; i < ordered.size(); i++) {
        const TaskRecord& task = ordered[i];
        report << "    { \"id\": " << quoteText(task.id) << ", \"x\": " << task.tile.x
               << ", \"y\": " << task.tile.y << ", \"width\": " << task.tile.width
               << ", \"height\": " << task.tile.height << ", \"attempts\": [\n";
        for (std::size_t j = 0; j < task.attempts.size(); j++) {
            const Attempt& attempt = task.attempts[j];
            report << "      { \"worker_id\": " << quoteText(attempt.workerId)
                   << ", \"sent_ms\": " << attempt.sentMs << ", \"ended_ms\": " << attempt.endedMs
                   << ", \"outcome\": " << quoteText(attempt.outcome);
            if (attempt.outcome == "lost") {
                report << ", \"last_message_ms\": " << attempt.lastMessageMs;
            }
            report << " }" << (j + 1 < task.attempts.size() ? "," : "") << "\n";
        }
        report << "    ] }" << (i + 1 < ordered.size() ? "," : "") << "\n";
    }
    report << "  ],\n  \"totals\": { \"workers\": " << _workers.size()
           << ", \"tasks\": " << _tasks.size() << ", \"attempts\": " << attempts
           << ", \"kept\": " << kept << ", \"rejected\": " << rejected << ", \"failed\": " << failed
           << ", \"lost\": " << lost << ", \"late\": " << late << ", \"cancelled\": " << cancelled
           << " }\n}\n";

    _console.line("summary status=" + std::string(complete ? "success" : "failed") +
                  " duration_ms=" + std::to_string(_loadMs + renderMs + saveMs) +
                  " load_ms=" + std::to_string(_loadMs) + " render_ms=" + std::to_string(renderMs) +
                  " save_ms=" + std::to_string(saveMs));
    _console.line("summary workers=" + std::to_string(_workers.size()) +
                  " tasks=" + std::to_string(_tasks.size()) +
                  " attempts=" + std::to_string(attempts) + " kept=" + std::to_string(kept) +
                  " rejected=" + std::to_string(rejected) + " failed=" + std::to_string(failed) +
                  " lost=" + std::to_string(lost) + " late=" + std::to_string(late) +
                  " cancelled=" + std::to_string(cancelled));
    _console.line("summary folder=" + folder);
    return folder;
}
