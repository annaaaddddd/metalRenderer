#pragma once

// ===========================================================================
//  YOUR CODE. The app layer calls exactly these functions; everything behind
//  them (the RHI, the Metal 4 backend, later the Vulkan backend) is yours to
//  design. See docs/briefs/phase0-rhi.md for the questions to answer first.
// ===========================================================================

#include "app/NativeSurface.h"
#include "bench/Benchmark.h"
#include "core/Types.h"

#include <filesystem>
#include <span>

struct ImDrawData;

struct RendererDesc {
    NativeSurface surface;
    u32 width = 0;  // drawable size in pixels
    u32 height = 0;
    bool vsync = true;
    bool gpuValidation = false;
};

struct FrameInput {
    f64 timeSeconds = 0.0;
    f64 deltaSeconds = 0.0;
    u64 frameNumber = 0;
    const ImDrawData* imgui = nullptr; // null until the ImGui renderer exists
};

class Renderer {
public:
    bool init(const RendererDesc& desc);
    void shutdown();

    void resize(u32 width, u32 height);
    void render(const FrameInput& frame);

    // Called by the hot-reload watcher when a shader source changes.
    void onShaderChanged(const std::filesystem::path& file);

    // Per-pass GPU times that became available since the last call
    // (they arrive late because of frames in flight). Used by the benchmark.
    std::span<const PassTiming> gpuTimings() const;

    // For benchmark metadata, e.g. "Apple M3 Pro".
    const char* deviceName() const;

    // True once the backend can draw ImGui; until then the app skips the UI.
    bool supportsImGui() const;

    // The renderer-side ImGui NewFrame (e.g. ImGui_ImplMetal4_NewFrame, or
    // your own RHI-based ImGui renderer). Called before ImGui::NewFrame().
    void beginImGuiFrame();
};
