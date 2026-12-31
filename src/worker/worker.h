#pragma once

#include <atomic>
#include <map>
#include <string>

#include "net/connection.h"
#include "scene/scene_reader.h"

struct WorkerOptions {
    std::string host;
    int port = 24600;
    std::string group;
    std::string login;
    bool quiet = false;
};

// Connects to one controller after another. For each render it receives the
// scene, asks for rectangles, renders them, and sends the pixels back.
class Worker {
  public:
    explicit Worker(const WorkerOptions& options);

    void run(const std::atomic<bool>& stop);

  private:
    void serve(Connection& connection);
    void say(const std::string& text) const;

    WorkerOptions _options;
};
