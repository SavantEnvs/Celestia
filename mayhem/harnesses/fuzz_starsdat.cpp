// Binary star database (stars.dat): StarDatabaseBuilder::loadBinary(std::istream&) + finish().
#include <cstdint>
#include <memory>
#include <sstream>
#include <string>

#include <celengine/meshmanager.h>
#include <celengine/stardb.h>
#include <celengine/stardbbuilder.h>
#include <celengine/texmanager.h>
#include <celengine/urlmanager.h>

#include "fuzz_common.h"

extern "C" int LLVMFuzzerInitialize(int*, char***)
{
    CelFuzzInitLogger();
    return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    std::istringstream in(std::string(reinterpret_cast<const char*>(data), size), std::ios::in | std::ios::binary);
    celestia::engine::GeometryPaths geometryPaths;
    celestia::engine::TexturePaths texturePaths;
    celestia::engine::UrlManager urlManager;
    StarDatabaseBuilder builder(geometryPaths, texturePaths, urlManager);
    builder.loadBinary(in);
    auto db = builder.finish();
    (void)db;
    return 0;
}
