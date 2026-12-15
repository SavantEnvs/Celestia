// SSC solar system catalogs (text): SolarSystemsBuilder::parseSsc(std::istream&, dir) + finish(),
// set up as src/celestia/loadsso.cpp and CelestiaCore::initSimulation do it.
#include <cstdint>
#include <memory>
#include <sstream>
#include <string>

#include <celengine/meshmanager.h>
#include <celengine/resourcesystem.h>
#include <celengine/solarsys.h>
#include <celengine/stardb.h>
#include <celengine/stardbbuilder.h>
#include <celengine/starname.h>
#include <celengine/texmanager.h>
#include <celengine/universe.h>
#include <celengine/urlmanager.h>

#include "fuzz_common.h"

namespace engine = celestia::engine;

namespace
{
// A fixed one-star catalog, so bodies can attach to the Sun (catalog number 0) as they do in
// the shipped data. It is rebuilt for every input: parseSsc attaches solar systems to stars.
constexpr const char* kSolStc =
    "0 \"Sol\"\n{\n\tRA 0\n\tDec 0\n\tDistance 0.0000158\n\tSpectralType \"G2V\"\n\tAbsMag 4.83\n}\n";
}

extern "C" int LLVMFuzzerInitialize(int*, char***)
{
    CelFuzzInitLogger();
    return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    // Same ownership and destruction order as CelestiaCore::initSimulation's PendingResources:
    // the resource system outlives the geometry manager, which outlives the universe.
    engine::ResourceSystem system(1);
    auto geometryPaths = std::make_shared<engine::GeometryPaths>();
    auto texturePaths = std::make_shared<engine::TexturePaths>();
    auto geometry = std::make_shared<engine::GeometryManager>(geometryPaths, texturePaths, system);
    auto universe = std::make_unique<Universe>(geometry, std::make_unique<engine::UrlManager>());

    {
        std::istringstream stc(kSolStc);
        StarDatabaseBuilder starBuilder(*geometryPaths, *texturePaths, *universe->getUrlManager());
        starBuilder.setNameDatabase(std::make_unique<StarNameDatabase>());
        starBuilder.load(stc, ".");
        universe->setStarCatalog(starBuilder.finish());
    }

    universe->setSolarSystemCatalog(std::make_unique<SolarSystemCatalog>());
    SolarSystemsBuilder builder(*universe, *geometryPaths, *texturePaths, *universe->getUrlManager());
    std::istringstream in(std::string(reinterpret_cast<const char*>(data), size));
    builder.parseSsc(in, ".");
    builder.finish();

    universe.reset();
    geometry.reset();
    return 0;
}
