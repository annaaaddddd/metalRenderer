#pragma once

#include "bench/Benchmark.h"
#include "core/CommandLine.h"
#include "core/FileWatcher.h"
#include "renderer/Renderer.h"

struct SDL_Window;

// Platform layer: owns the window, the event loop, hot reload and the
// benchmark harness. Knows nothing about graphics APIs beyond creating the
// native surface each backend needs.
class App {
public:
    bool init(const AppOptions& options);
    int run(); // returns the process exit code
    void shutdown();

private:
    bool initWindow();
    bool pumpEvents(); // false once the user asked to quit
    void drawStatsWindow();

    AppOptions m_options;
    SDL_Window* m_window = nullptr;
    void* m_metalView = nullptr; // SDL_MetalView
    Renderer m_renderer;
    FileWatcher m_shaderWatcher;
    BenchmarkRecorder m_benchmark;

    u64 m_frameNumber = 0;
    f64 m_cpuFrameMs = 0.0;
};
