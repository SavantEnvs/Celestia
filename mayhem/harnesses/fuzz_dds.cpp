// DDS texture decoder: celestia::engine::LoadDDSImage(path).
#include <cstdint>
#include <memory>

#include <celimage/image.h>
#include <celimage/imageformats.h>

#include "fuzz_common.h"

static CelFuzzTempFile* g_file;

extern "C" int LLVMFuzzerInitialize(int*, char***)
{
    CelFuzzInitLogger();
    g_file = new CelFuzzTempFile(".dds");
    return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    auto img = celestia::engine::LoadDDSImage(g_file->write(data, size));
    if (img != nullptr)
        (void)img->getSize();
    return 0;
}
