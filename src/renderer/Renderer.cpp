#include "renderer/Renderer.h"

#include "core/Log.h"

// ===========================================================================
//  YOUR CODE. These are empty stubs so the scaffolding builds and the window
//  opens. Phase 0 goal for this file: create the device, the Metal 4 command
//  queue and per-frame allocators, keep N frames in flight, clear the
//  drawable to a colour, and resolve GPU timestamps into gpuTimings().
// ===========================================================================

bool Renderer::init(const RendererDesc& desc)
{
    // TODO(you): create the RHI device + swapchain from desc.surface.
    LOG_INFO("Renderer::init stub (%ux%u) - nothing is drawn yet", desc.width, desc.height);
    return true;
}

void Renderer::shutdown()
{
    // TODO(you): wait for the GPU to go idle, then release everything.
}

void Renderer::resize(u32 width, u32 height)
{
    // TODO(you): resize the swapchain / drawable-size-dependent targets.
    LOG_DEBUG("resize %ux%u", width, height);
}

void Renderer::render(const FrameInput& frame)
{
    // TODO(you): wait for the frame slot, encode, commit, present.
    (void)frame;
}

void Renderer::onShaderChanged(const std::filesystem::path& file)
{
    // TODO(you): recompile the affected pipelines; keep the old ones on error.
    LOG_INFO("shader changed: %s", file.c_str());
}

std::span<const PassTiming> Renderer::gpuTimings() const
{
    // TODO(you): return the timings resolved from the timestamp counters.
    return {};
}

const char* Renderer::deviceName() const
{
    return "unknown";
}

bool Renderer::supportsImGui() const
{
    return false;
}

void Renderer::beginImGuiFrame()
{
    // TODO(you): renderer-side ImGui NewFrame.
}
