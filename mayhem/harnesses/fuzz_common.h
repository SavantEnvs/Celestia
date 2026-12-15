// Shared helpers for the Celestia fuzz harnesses (mayhem layer).
#pragma once

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <unistd.h>

#include <celutil/logger.h>

// Celestia's global logger is null until created (test/doctest_main.cpp does the same);
// every loader logs through it. Created once, at Error level, and never changed afterwards.
static inline void CelFuzzInitLogger()
{
    static bool done = false;
    if (!done)
    {
        celestia::util::CreateLogger(celestia::util::Level::Error);
        done = true;
    }
}

// Path-based loaders (DDS, BMP, trajectories, orientations) take only a filename and pick
// the format from its extension, so the input is written to a per-process scratch file under
// $TMPDIR (default /tmp) with that extension. The file is rewritten for every input.
class CelFuzzTempFile
{
public:
    explicit CelFuzzTempFile(const char* suffix)
    {
        const char* tmp = std::getenv("TMPDIR");
        std::string dir = (tmp != nullptr && *tmp != '\0') ? tmp : "/tmp";
        std::string tmpl = dir + "/celfuzz-XXXXXX" + suffix;
        int fd = mkstemps(tmpl.data(), static_cast<int>(std::char_traits<char>::length(suffix)));
        if (fd < 0)
            std::abort();
        close(fd);
        m_path = tmpl;
    }

    ~CelFuzzTempFile() { std::remove(m_path.c_str()); }

    const std::filesystem::path& write(const uint8_t* data, size_t size)
    {
        FILE* f = std::fopen(m_path.c_str(), "wb");
        if (f == nullptr)
            std::abort();
        if (size > 0 && std::fwrite(data, 1, size, f) != size)
            std::abort();
        std::fclose(f);
        m_fspath = m_path;
        return m_fspath;
    }

private:
    std::string m_path;
    std::filesystem::path m_fspath;
};
