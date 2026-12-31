#pragma once

#include <chrono>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include "console/console.h"
#include "farm/picture.h"
#include "farm/tiles.h"
#include "net/connection.h"
#include "protocol/messages.h"
#include "scene/scene_reader.h"

struct ControllerOptions {
    std::string scene = "scenes/set-1/set.json";
    int port = 24600;
    // Silence longer than this gives the rectangle to another worker.
    int timeoutSeconds = 20;
};

class Controller {
  public:
    explicit Controller(const ControllerOptions& options);

    int port() const;
    std::string run();

  private:
    struct Attempt {
        std::string workerId;
        int sentMs = 0;
        int endedMs = 0;
        std::string outcome;
        int lastMessageMs = 0;
        bool hasLastMessage = false;
    };

    struct TaskRecord {
        Tile tile;
        std::string id;
        std::vector<Attempt> attempts;
        bool kept = false;
        int assigned = -1;
    };

    struct WorkerRecord {
        std::string id;
        std::string group;
        std::string login;
        int joinedMs = 0;
        int leftMs = 0;
        std::string leftReason;
        int keptCount = 0;
        int lastMessageMs = 0;
    };

    void serve(std::unique_ptr<Connection> connection);
    int nowMs() const;
    int nextWaiting();
    bool allKept() const;
    std::string save();

    ControllerOptions _options;
    SceneData _data;
    SceneMessage _packed;
    std::string _sceneBytes;
    std::vector<std::pair<std::string, std::string>> _fileBytes;
    std::vector<TaskRecord> _tasks;
    Picture _result;
    Listener _listener;
    Console _console;
    std::chrono::steady_clock::time_point _started;
    std::string _startedAt;
    std::string _folderName;
    int _loadMs = 0;

    std::mutex _mutex;
    std::vector<WorkerRecord> _workers;
    std::vector<Connection*> _open;
    int _nextWorker = 1;
    bool _finished = false;
};
