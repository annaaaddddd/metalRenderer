#include "core/Log.h"

#include <cstdarg>
#include <cstdio>
#include <cstring>

namespace {

const char* levelTag(LogLevel level)
{
    switch (level) {
    case LogLevel::Debug: return "debug";
    case LogLevel::Info: return "info ";
    case LogLevel::Warn: return "warn ";
    case LogLevel::Error: return "ERROR";
    }
    return "?";
}

const char* baseName(const char* path)
{
    const char* slash = std::strrchr(path, '/');
    return slash ? slash + 1 : path;
}

} // namespace

void logMessage(LogLevel level, const char* file, int line, const char* fmt, ...)
{
#ifndef RENDERER_DEBUG
    if (level == LogLevel::Debug)
        return;
#endif
    FILE* out = level >= LogLevel::Warn ? stderr : stdout;
    std::fprintf(out, "[%s] %s:%d: ", levelTag(level), baseName(file), line);

    va_list args;
    va_start(args, fmt);
    std::vfprintf(out, fmt, args);
    va_end(args);

    std::fputc('\n', out);
}
