// STC star catalog (text): StarDatabaseBuilder::load(std::istream&) + finish().
#include <cstdint>
#include <memory>
#include <sstream>
#include <string>

#include <celengine/meshmanager.h>
#include <celengine/stardb.h>
#include <celengine/stardbbuilder.h>
#include <celengine/starname.h>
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
    std::istringstream in(std::string(reinterpret_cast<const char*>(data), size));
    celestia::engine::GeometryPaths geometryPaths;
    celestia::engine::TexturePaths texturePaths;
    celestia::engine::UrlManager urlManager;
    StarDatabaseBuilder builder(geometryPaths, texturePaths, urlManager);
    // src/celestia/loadstars.cpp always sets a name database before loading any STC file
    // (an empty one when no star-names file is available); load() dereferences it.
    builder.setNameDatabase(std::make_unique<StarNameDatabase>());
    builder.load(in, ".");
    auto db = builder.finish();
    (void)db;
    return 0;
}
