// Sampled trajectories (.xyz / .xyzv / binary .xyzvbin): celestia::ephem::LoadSampledTrajectory().
// The first input byte selects the file type (Celestia picks the reader by extension), the
// interpolation and the precision; the rest of the input is the file.
#include <cstdint>
#include <memory>

#include <celephem/orbit.h>
#include <celephem/samporbit.h>

#include "fuzz_common.h"

static CelFuzzTempFile* g_files[3];

extern "C" int LLVMFuzzerInitialize(int*, char***)
{
    CelFuzzInitLogger();
    g_files[0] = new CelFuzzTempFile(".xyz");
    g_files[1] = new CelFuzzTempFile(".xyzv");
    g_files[2] = new CelFuzzTempFile(".xyzvbin");
    return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    if (size < 1)
        return -1;
    uint8_t sel = data[0];
    CelFuzzTempFile* file = g_files[(sel & 3) % 3];
    auto interp = (sel & 4) ? celestia::ephem::TrajectoryInterpolation::Linear
                            : celestia::ephem::TrajectoryInterpolation::Cubic;
    auto prec = (sel & 8) ? celestia::ephem::TrajectoryPrecision::Single
                          : celestia::ephem::TrajectoryPrecision::Double;
    auto orbit = celestia::ephem::LoadSampledTrajectory(file->write(data + 1, size - 1), interp, prec);
    if (orbit != nullptr)
    {
        double begin = 0.0, end = 0.0;
        orbit->getValidRange(begin, end);
        (void)orbit->positionAtTime(begin);
        (void)orbit->positionAtTime((begin + end) / 2.0);
        (void)orbit->positionAtTime(end);
        (void)orbit->velocityAtTime((begin + end) / 3.0);
    }
    return 0;
}
