#include "core/CommandLine.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {

void printUsage(const char* exe)
{
    std::printf(
        "usage: %s [options]\n"
        "  --size WxH              window size in points (default 1600x900);\n"
        "                          the drawable is 2x that in pixels on Retina\n"
        "  --no-vsync              present without waiting for vblank\n"
        "  --validation / --no-validation\n"
        "                          force GPU API validation on or off\n"
        "  --scene PATH            glTF scene to load\n"
        "  --benchmark             fixed-length run that writes CSVs and exits\n"
        "  --warmup N              frames to skip before recording (default 120)\n"
        "  --frames N              frames to record (default 600)\n"
        "  --label NAME            run label used in output file names\n"
        "  --out DIR               output directory (default bench-results)\n",
        exe);
}

bool parseU32(const char* text, u32& out)
{
    char* end = nullptr;
    unsigned long value = std::strtoul(text, &end, 10);
    if (end == text || *end != '\0')
        return false;
    out = static_cast<u32>(value);
    return true;
}

bool parseSize(const char* text, u32& w, u32& h)
{
    unsigned int pw = 0, ph = 0;
    if (std::sscanf(text, "%ux%u", &pw, &ph) != 2 || pw == 0 || ph == 0)
        return false;
    w = pw;
    h = ph;
    return true;
}

} // namespace

bool parseCommandLine(int argc, char** argv, AppOptions& out)
{
    for (int i = 1; i < argc; ++i) {
        const char* arg = argv[i];
        const char* next = i + 1 < argc ? argv[i + 1] : nullptr;
        auto needValue = [&]() -> const char* {
            if (!next) {
                std::fprintf(stderr, "missing value for %s\n", arg);
                return nullptr;
            }
            ++i;
            return next;
        };

        if (!std::strcmp(arg, "--help") || !std::strcmp(arg, "-h")) {
            printUsage(argv[0]);
            return false;
        } else if (!std::strcmp(arg, "--size")) {
            const char* v = needValue();
            if (!v || !parseSize(v, out.width, out.height)) {
                std::fprintf(stderr, "--size expects WxH, e.g. 1920x1080\n");
                return false;
            }
        } else if (!std::strcmp(arg, "--no-vsync")) {
            out.vsync = false;
        } else if (!std::strcmp(arg, "--validation")) {
            out.gpuValidation = true;
        } else if (!std::strcmp(arg, "--no-validation")) {
            out.gpuValidation = false;
        } else if (!std::strcmp(arg, "--scene")) {
            const char* v = needValue();
            if (!v)
                return false;
            out.scenePath = v;
        } else if (!std::strcmp(arg, "--benchmark")) {
            out.benchmark = true;
        } else if (!std::strcmp(arg, "--warmup")) {
            const char* v = needValue();
            if (!v || !parseU32(v, out.benchmarkWarmupFrames))
                return false;
        } else if (!std::strcmp(arg, "--frames")) {
            const char* v = needValue();
            if (!v || !parseU32(v, out.benchmarkFrames) || out.benchmarkFrames == 0)
                return false;
        } else if (!std::strcmp(arg, "--label")) {
            const char* v = needValue();
            if (!v)
                return false;
            out.benchmarkLabel = v;
        } else if (!std::strcmp(arg, "--out")) {
            const char* v = needValue();
            if (!v)
                return false;
            out.benchmarkOutDir = v;
        } else {
            std::fprintf(stderr, "unknown option: %s\n", arg);
            printUsage(argv[0]);
            return false;
        }
    }

    if (out.benchmark) {
        // Numbers must not be capped by the display or slowed by validation.
        out.vsync = false;
        out.gpuValidation = false;
    }
    return true;
}
