#include "core/FileWatcher.h"

#include "core/Log.h"

#include <algorithm>

namespace fs = std::filesystem;

void FileWatcher::watch(const fs::path& root, std::initializer_list<const char*> extensions,
                        Callback onChange)
{
    m_root = root;
    m_extensions.assign(extensions.begin(), extensions.end());
    m_onChange = std::move(onChange);
    m_stamps.clear();

    std::error_code ec;
    if (!fs::is_directory(m_root, ec)) {
        LOG_WARN("file watcher: %s is not a directory, hot reload disabled", m_root.c_str());
        return;
    }
    scan(/*notify=*/false); // record the initial state without firing callbacks
    LOG_INFO("watching %s for changes (%zu files)", m_root.c_str(), m_stamps.size());
}

void FileWatcher::poll()
{
    if (!m_onChange)
        return;
    auto now = std::chrono::steady_clock::now();
    if (now - m_lastPoll < interval)
        return;
    m_lastPoll = now;
    scan(/*notify=*/true);
}

void FileWatcher::scan(bool notify)
{
    std::error_code ec;
    fs::recursive_directory_iterator it(m_root, fs::directory_options::skip_permission_denied, ec);
    if (ec)
        return;

    for (const fs::recursive_directory_iterator end; it != end; it.increment(ec)) {
        if (ec)
            break;
        const fs::directory_entry& entry = *it;
        if (!entry.is_regular_file(ec))
            continue;

        const std::string ext = entry.path().extension().string();
        bool wanted = std::any_of(m_extensions.begin(), m_extensions.end(),
                                  [&](const std::string& e) { return e == ext; });
        if (!wanted)
            continue;

        fs::file_time_type stamp = entry.last_write_time(ec);
        if (ec)
            continue;

        auto [slot, inserted] = m_stamps.try_emplace(entry.path().string(), stamp);
        if (!inserted && slot->second != stamp) {
            slot->second = stamp;
            if (notify)
                m_onChange(entry.path());
        } else if (inserted && notify) {
            m_onChange(entry.path()); // a new file appeared
        }
    }
}
