#pragma once

#include "core/Types.h"

#include <span>
#include <string>
#include <utility>
#include <vector>

struct AppOptions;

// One GPU pass timing for one frame, as resolved by the backend's timestamp
// queries (Metal: MTL4CounterHeap, Vulkan: VkQueryPool of timestamps).
struct PassTiming {
    std::string name;
    f64 gpuMs = 0.0;
};

// Records per-frame CPU and per-pass GPU times during a fixed-length run and
// writes them out, so every number in the README traces back to a CSV.
//
// Output, in <outDir>/:
//   <label>-frames.csv   one row per (frame, pass): raw data for plotting
//   <label>-summary.csv  one row per pass: mean / median / p95 / min / max
//   <label>-meta.txt     commit, device, resolution, frame counts
class BenchmarkRecorder {
public:
    void begin(const AppOptions& options);

    // Free-form metadata (device name, scene, feature toggles, ...).
    void setMeta(std::string key, std::string value);

    // Call once per frame with the CPU frame time and the GPU pass timings
    // that became available this frame. GPU timings usually arrive a few
    // frames late (frames in flight) - that is fine, they are aggregated.
    void recordFrame(f64 cpuFrameMs, std::span<const PassTiming> gpuPasses);

    bool active() const { return m_active; }
    bool finished() const { return m_active && m_recorded >= m_frameCount; }

    // Writes the files and prints a short summary. Returns false on I/O error.
    bool write() const;

private:
    struct Sample {
        u32 frame;
        std::string pass; // "cpu_frame" for the CPU row
        f64 ms;
    };

    bool m_active = false;
    u32 m_warmup = 0;
    u32 m_frameCount = 0;
    u32 m_seen = 0;
    u32 m_recorded = 0;
    std::string m_label;
    std::string m_outDir;
    std::vector<std::pair<std::string, std::string>> m_meta;
    std::vector<Sample> m_samples;
};
