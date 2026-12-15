// Sampled orientations (.q): celestia::ephem::LoadSampledOrientation().
#include <cstdint>
#include <memory>

#include <celephem/rotation.h>
#include <celephem/samporient.h>

#include "fuzz_common.h"

static CelFuzzTempFile* g_file;

extern "C" int LLVMFuzzerInitialize(int*, char***)
{
    CelFuzzInitLogger();
    g_file = new CelFuzzTempFile(".q");
    return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    auto rot = celestia::ephem::LoadSampledOrientation(g_file->write(data, size));
    if (rot != nullptr)
    {
        double begin = 0.0, end = 0.0;
        rot->getValidRange(begin, end);
        (void)rot->spin(begin);
        (void)rot->spin((begin + end) / 2.0);
        (void)rot->spin(end);
    }
    return 0;
}
