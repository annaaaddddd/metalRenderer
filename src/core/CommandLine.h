#pragma once

#include "core/Types.h"

#include <string>

struct AppOptions {
    u32 width = 1600;
    u32 height = 900;
    bool vsync = true;
    bool gpuValidation =
#ifdef RENDERER_DEBUG
        true;
#else
        false;
#endif
    std::string scenePath; // empty until Phase 1 adds glTF loading

    // Benchmark mode: fixed run, no vsync, writes CSVs, then quits.
    bool benchmark = false;
    u32 benchmarkWarmupFrames = 120;
    u32 benchmarkFrames = 600;
    std::string benchmarkLabel = "run"; // e.g. "bindless-on", goes into file names
    std::string benchmarkOutDir = "bench-results";
};

// Returns false if the program should exit (bad arguments or --help).
bool parseCommandLine(int argc, char** argv, AppOptions& out);
