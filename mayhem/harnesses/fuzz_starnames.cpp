// Star names (starnames.dat, text) and catalog cross indices (hdxindex.dat / saoxindex.dat,
// binary): StarNameDatabase::readNames(std::istream&) and StarNameDatabase::loadCrossIndex(),
// the two readers src/celestia/loadstars.cpp feeds from the paths in celestia.cfg.
#include <cstdint>
#include <memory>
#include <sstream>
#include <string>

#include <celengine/starname.h>

#include "fuzz_common.h"

extern "C" int LLVMFuzzerInitialize(int*, char***)
{
    CelFuzzInitLogger();
    return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    const std::string bytes(reinterpret_cast<const char*>(data), size);

    std::istringstream names(bytes, std::ios::in | std::ios::binary);
    std::unique_ptr<StarNameDatabase> db = StarNameDatabase::readNames(names);

    // loadstars.cpp loads the cross indices into the names database it read (or an empty one).
    if (db != nullptr)
        (void)db->findCatalogNumberByName("ALF Cen A", false);
    else
        db = std::make_unique<StarNameDatabase>();
    std::istringstream xindex(bytes, std::ios::in | std::ios::binary);
    if (db->loadCrossIndex(StarCatalog::HenryDraper, xindex))
    {
        (void)db->searchCrossIndexForCatalogNumber(StarCatalog::HenryDraper, 1);
        (void)db->crossIndex(StarCatalog::HenryDraper, 1);
    }
    return 0;
}
