#pragma once

#include "core/Types.h"

#include <chrono>
#include <filesystem>
#include <functional>
#include <string>
#include <unordered_map>

// Polling file watcher for shader hot reload.
//
// Polling a small directory a few times per second is cheap and identical on
// macOS and Windows. If it ever shows up in a profile, swap the internals for
// FSEvents / ReadDirectoryChangesW; the interface stays the same.
class FileWatcher {
public:
    using Callback = std::function<void(const std::filesystem::path& changedFile)>;

    // Watches every regular file under `root` (recursively) whose extension is
    // in `extensions`, e.g. {".metal", ".slang", ".hlsl"}.
    void watch(const std::filesystem::path& root, std::initializer_list<const char*> extensions,
               Callback onChange);

    // Call once per frame; only touches the file system every `interval`.
    void poll();

    std::chrono::milliseconds interval{250};

private:
    void scan(bool notify);

    std::filesystem::path m_root;
    std::vector<std::string> m_extensions;
    Callback m_onChange;
    std::unordered_map<std::string, std::filesystem::file_time_type> m_stamps;
    std::chrono::steady_clock::time_point m_lastPoll{};
};
