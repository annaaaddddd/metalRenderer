# ADR 0001: Build system and platform layer

- Status: accepted
- Date: 2026-12-17

## Context

The renderer targets two explicit APIs: Metal 4 on an Apple M3 Pro (from day one) and Vulkan on an RTX 3090 Ti (from February 2027). The build and the platform layer must work on both machines without the graphics code knowing which window system it runs on. Every optimization in this project is reported with before/after numbers, so the build also has to make those numbers reproducible.

## Decisions

| Area | Choice | Alternatives considered |
|---|---|---|
| Build | CMake with presets: `debug`, `release` (Ninja) and `xcode` (for GPU frame capture and the shader debugger) | Xcode project only (no Windows); premake |
| Dependencies | Git submodules pinned to release tags: metal-cpp `macOS26.4_iOS26.4`, SDL `3.4.22`, Dear ImGui `v1.93.1` | Vendored copies (the old repo did this, and it went stale); FetchContent (needs network on every clean configure) |
| metal-cpp version | macOS 26.4, matching the OS the code runs on | macOS 27 headers would declare APIs the M3 machine's OS doesn't have |
| Window and input | SDL3: built-in Metal view and Vulkan surface creation, file drop, gamepads, official ImGui backend | GLFW: lighter, but needs an Objective-C++ shim for `CAMetalLayer` and has fewer features |
| Language | C++20, exceptions off. Standard-library calls that can throw use their `error_code` overloads | Exceptions on: simpler, but not the norm in engine code |
| Hot reload | Polling file watcher on `shaders/` (4 Hz) | FSEvents / ReadDirectoryChangesW: faster, but platform-specific. Revisit if polling shows up in a profile |
| Benchmark output | Raw per-frame CSV + per-pass summary CSV + metadata file. The commit hash is regenerated on every build and marked `-dirty` for uncommitted changes | Printing to the console only: numbers can't be traced back to code |

## The boundary

`App` (platform) owns the window, events, hot reload and the benchmark harness. It talks to `Renderer` through a narrow interface (`init`, `resize`, `render`, `gpuTimings`, ...) and passes a `NativeSurface` with the `CAMetalLayer` (or, later, the SDL window for `SDL_Vulkan_CreateSurface`). Nothing graphics-API-specific crosses that line except those native handles.

## Benchmark resolution

`--size` is in window points. On a Retina display the drawable is larger, and a window that doesn't fit the screen is clamped by the OS. The benchmark therefore records the real drawable size in pixels (`drawable_pixels`), not the requested size.

## Comparison with WebGPU

In a WebGPU app, the browser plays the role of this platform layer: the canvas is the surface, `requestAnimationFrame` is the frame loop, and frame pacing and presentation are implicit. Here they are explicit. The app decides when to pump events, how many frames run ahead, and when to acquire the drawable. That control is what makes the frame-pacing and latency numbers measurable.

## Verified against

- SDL 3.4.22 headers (`SDL_video.h`, `SDL_metal.h`, `SDL_events.h`)
- Dear ImGui v1.93.1 `examples/example_sdl3_metal4/main.mm` (call order for the ImGui frame, DPI scaling)
- metal-cpp README (single implementation translation unit)
- Apple, [Understanding the Metal 4 core API](https://developer.apple.com/documentation/metal/understanding-the-metal-4-core-api)
