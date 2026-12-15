// DSC deep-sky catalog: DSODatabaseBuilder::load(std::istream&) + finish().
#include <cstdint>
#include <memory>
#include <sstream>
#include <string>

#include <celengine/dsodb.h>
#include <celengine/dsodbbuilder.h>
#include <celengine/meshmanager.h>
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
    celestia::engine::UrlManager urlManager;
    DSODatabaseBuilder builder(geometryPaths, urlManager);
    builder.load(in, ".");
    auto db = builder.finish();
    (void)db;
    return 0;
}
