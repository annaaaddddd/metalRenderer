# Renderer (working name)

A GPU-driven renderer with Metal 4 and Vulkan backends, written from scratch. Work in progress: the plan runs through March 2027, and every optimization comes with before/after numbers.

> The tutorial-era code (an animated triangle and a rotating cube) is preserved at the [`v0-tutorial`](../../tree/v0-tutorial) tag.

## Status

Phase 0: build system, platform layer, benchmark harness and shader hot reload are in place. The Metal 4 backend is being written.

## Building

Requirements: macOS 26 or later, Xcode 26 or later, CMake 3.28 or later, Ninja.

```bash
git clone --recursive <repo-url>
cmake --preset debug
cmake --build --preset debug
./build/debug/src/renderer
```

If you cloned without `--recursive`, run `git submodule update --init --depth 1` first.

| Preset | Use |
|---|---|
| `debug` | Day-to-day development: asserts and GPU validation on |
| `release` | Benchmark numbers |
| `xcode` | Generates an Xcode project, for GPU frame capture and the shader debugger |

## Benchmarks

```bash
./build/release/src/renderer --benchmark --size 1280x720 --label baseline
```

This writes `bench-results/baseline-frames.csv` (per frame, per pass), `baseline-summary.csv` (median, p95, mean, min, max) and `baseline-meta.txt` (commit, device, drawable size). Run `--help` for all options.

## Layout

```
src/app/        window, event loop, hot reload, benchmark driver (SDL3)
src/core/       logging, asserts, command line, file watcher
src/bench/      benchmark recorder and CSV output
src/renderer/   renderer entry points
src/platform/   per-API glue (metal-cpp implementation unit)
shaders/        shader sources, watched for hot reload
external/       pinned submodules: metal-cpp, SDL3, Dear ImGui
docs/decisions/ architecture decision records
```
