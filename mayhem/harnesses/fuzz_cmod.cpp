// CMOD model loader (binary and ASCII): cmod::ModelLoader::load(std::istream&).
#include <cstdint>
#include <filesystem>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include <celmodel/model.h>
#include <celmodel/modelfile.h>
#include <celutil/texhandle.h>

#include "fuzz_common.h"

namespace
{
// Same texture-handle mapping as test/integration/cmod_bin_ascii_roundtrip_test.cpp.
// A fresh loader (and path table) is used for every input.
class FuzzModelLoader : public cmod::ModelLoader
{
public:
    std::vector<std::filesystem::path> paths;

protected:
    celestia::util::TextureHandle getHandle(const std::filesystem::path& path, bool) override
    {
        for (std::size_t i = 0; i < paths.size(); ++i)
            if (paths[i] == path)
                return static_cast<celestia::util::TextureHandle>(i);
        paths.push_back(path);
        return static_cast<celestia::util::TextureHandle>(paths.size() - 1);
    }
};
}

extern "C" int LLVMFuzzerInitialize(int*, char***)
{
    CelFuzzInitLogger();
    return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    std::istringstream in(std::string(reinterpret_cast<const char*>(data), size), std::ios::in | std::ios::binary);
    FuzzModelLoader loader;
    std::unique_ptr<cmod::Model> model = loader.load(in);
    if (model != nullptr)
    {
        (void)model->getMeshCount();
        (void)model->getMaterialCount();
    }
    return 0;
}
