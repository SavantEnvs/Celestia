// JPL DE4xx binary ephemeris: celestia::ephem::JPLEphemeris::load(std::istream&).
#include <cstdint>
#include <memory>
#include <sstream>
#include <string>

#include <celephem/jpleph.h>

#include "fuzz_common.h"

extern "C" int LLVMFuzzerInitialize(int*, char***)
{
    CelFuzzInitLogger();
    return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    std::istringstream in(std::string(reinterpret_cast<const char*>(data), size), std::ios::in | std::ios::binary);
    auto eph = celestia::ephem::JPLEphemeris::load(in);
    if (eph != nullptr)
    {
        double t = eph->getStartDate();
        (void)eph->getPlanetPosition(celestia::ephem::JPLEphemItem::Earth, t);
        (void)eph->getPlanetPosition(celestia::ephem::JPLEphemItem::Moon, (t + eph->getEndDate()) / 2.0);
    }
    return 0;
}
