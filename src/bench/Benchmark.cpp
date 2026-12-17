#include "bench/Benchmark.h"

#include "core/CommandLine.h"
#include "core/Log.h"

#include "GitHash.h" // generated at build time by cmake/GitHash.cmake

#include <algorithm>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <map>

namespace fs = std::filesystem;

namespace {

struct Stats {
    f64 mean = 0, median = 0, p95 = 0, min = 0, max = 0;
    usize count = 0;
};

Stats computeStats(std::vector<f64> values)
{
    Stats s;
    s.count = values.size();
    if (values.empty())
        return s;
    std::sort(values.begin(), values.end());
    f64 sum = 0;
    for (f64 v : values)
        sum += v;
    auto at = [&](f64 q) { return values[static_cast<usize>(q * static_cast<f64>(values.size() - 1) + 0.5)]; };
    s.mean = sum / static_cast<f64>(values.size());
    s.median = at(0.5);
    s.p95 = at(0.95);
    s.min = values.front();
    s.max = values.back();
    return s;
}

} // namespace

void BenchmarkRecorder::begin(const AppOptions& options)
{
    m_active = true;
    m_warmup = options.benchmarkWarmupFrames;
    m_frameCount = options.benchmarkFrames;
    m_label = options.benchmarkLabel;
    m_outDir = options.benchmarkOutDir;
    m_samples.reserve(static_cast<usize>(m_frameCount) * 16);

    setMeta("commit", RENDERER_GIT_HASH);
    setMeta("window_points", std::to_string(options.width) + "x" + std::to_string(options.height));
    setMeta("warmup_frames", std::to_string(m_warmup));
    setMeta("recorded_frames", std::to_string(m_frameCount));
    if (!options.scenePath.empty())
        setMeta("scene", options.scenePath);

    LOG_INFO("benchmark '%s': %u warmup + %u recorded frames", m_label.c_str(), m_warmup, m_frameCount);
}

void BenchmarkRecorder::setMeta(std::string key, std::string value)
{
    for (auto& [k, v] : m_meta) {
        if (k == key) {
            v = std::move(value);
            return;
        }
    }
    m_meta.emplace_back(std::move(key), std::move(value));
}

void BenchmarkRecorder::recordFrame(f64 cpuFrameMs, std::span<const PassTiming> gpuPasses)
{
    if (!m_active || finished())
        return;
    if (m_seen++ < m_warmup)
        return;

    const u32 frame = m_recorded++;
    m_samples.push_back({frame, "cpu_frame", cpuFrameMs});
    for (const PassTiming& p : gpuPasses)
        m_samples.push_back({frame, p.name, p.gpuMs});
}

bool BenchmarkRecorder::write() const
{
    std::error_code ec;
    fs::create_directories(m_outDir, ec);
    if (ec) {
        LOG_ERROR("cannot create %s: %s", m_outDir.c_str(), ec.message().c_str());
        return false;
    }

    const fs::path dir(m_outDir);
    const std::string framesPath = (dir / (m_label + "-frames.csv")).string();
    const std::string summaryPath = (dir / (m_label + "-summary.csv")).string();
    const std::string metaPath = (dir / (m_label + "-meta.txt")).string();

    // Raw samples.
    FILE* f = std::fopen(framesPath.c_str(), "w");
    if (!f) {
        LOG_ERROR("cannot write %s", framesPath.c_str());
        return false;
    }
    std::fprintf(f, "frame,pass,ms\n");
    for (const Sample& s : m_samples)
        std::fprintf(f, "%u,%s,%.4f\n", s.frame, s.pass.c_str(), s.ms);
    std::fclose(f);

    // Per-pass summary. std::map keeps the pass order stable across runs.
    std::map<std::string, std::vector<f64>> byPass;
    for (const Sample& s : m_samples)
        byPass[s.pass].push_back(s.ms);

    f = std::fopen(summaryPath.c_str(), "w");
    if (!f) {
        LOG_ERROR("cannot write %s", summaryPath.c_str());
        return false;
    }
    std::fprintf(f, "pass,samples,mean_ms,median_ms,p95_ms,min_ms,max_ms\n");
    LOG_INFO("%-24s %8s %8s %8s", "pass", "median", "p95", "mean");
    for (const auto& [pass, values] : byPass) {
        Stats s = computeStats(values);
        std::fprintf(f, "%s,%zu,%.4f,%.4f,%.4f,%.4f,%.4f\n", pass.c_str(), s.count, s.mean, s.median,
                     s.p95, s.min, s.max);
        LOG_INFO("%-24s %8.3f %8.3f %8.3f", pass.c_str(), s.median, s.p95, s.mean);
    }
    std::fclose(f);

    // Metadata.
    f = std::fopen(metaPath.c_str(), "w");
    if (!f) {
        LOG_ERROR("cannot write %s", metaPath.c_str());
        return false;
    }
    char when[32];
    std::time_t now = std::time(nullptr);
    std::strftime(when, sizeof(when), "%Y-%m-%dT%H:%M:%S", std::localtime(&now));
    std::fprintf(f, "label: %s\ndate: %s\n", m_label.c_str(), when);
    for (const auto& [k, v] : m_meta)
        std::fprintf(f, "%s: %s\n", k.c_str(), v.c_str());
    std::fclose(f);

    LOG_INFO("benchmark written to %s/%s-*", m_outDir.c_str(), m_label.c_str());
    return true;
}
