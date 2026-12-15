// celestia.cfg (text): ReadCelestiaConfig(path, CelestiaConfig&, TexturePaths&). It only takes
// a path, so the input goes through a per-process scratch file with the .cfg extension.
#include <cstdint>

#include <celengine/texmanager.h>
#include <celestia/configfile.h>

#include "fuzz_common.h"

static CelFuzzTempFile* g_file = nullptr;

extern "C" int LLVMFuzzerInitialize(int*, char***)
{
    CelFuzzInitLogger();
    g_file = new CelFuzzTempFile(".cfg");
    return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    const auto& path = g_file->write(data, size);
    CelestiaConfig config;
    celestia::engine::TexturePaths texturePaths;
    (void)ReadCelestiaConfig(path, config, texturePaths);
    return 0;
}
