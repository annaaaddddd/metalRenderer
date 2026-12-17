#pragma once

// Minimal printf-style logging. Deliberately not iostream-based: no
// allocations on the hot path and it works the same with exceptions off.

enum class LogLevel { Debug, Info, Warn, Error };

void logMessage(LogLevel level, const char* file, int line, const char* fmt, ...)
    __attribute__((format(printf, 4, 5)));

#define LOG_DEBUG(...) logMessage(LogLevel::Debug, __FILE__, __LINE__, __VA_ARGS__)
#define LOG_INFO(...) logMessage(LogLevel::Info, __FILE__, __LINE__, __VA_ARGS__)
#define LOG_WARN(...) logMessage(LogLevel::Warn, __FILE__, __LINE__, __VA_ARGS__)
#define LOG_ERROR(...) logMessage(LogLevel::Error, __FILE__, __LINE__, __VA_ARGS__)
