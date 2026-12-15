// 3DS model reader: Read3DSFile(std::istream&).
#include <cstdint>
#include <memory>
#include <sstream>
#include <string>

#include <cel3ds/3dsmodel.h>
#include <cel3ds/3dsread.h>

#include "fuzz_common.h"

extern "C" int LLVMFuzzerInitialize(int*, char***)
{
    CelFuzzInitLogger();
    return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    std::istringstream in(std::string(reinterpret_cast<const char*>(data), size), std::ios::in | std::ios::binary);
    std::unique_ptr<M3DScene> scene = Read3DSFile(in);
    (void)scene;
    return 0;
}
