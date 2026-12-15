// Legacy .cel script parser: celestia::scripts::CommandParser::parse().
#include <cstdint>
#include <sstream>
#include <string>

#include <celscript/common/scriptmaps.h>
#include <celscript/legacy/cmdparser.h>
#include <celscript/legacy/command.h>

#include "fuzz_common.h"

extern "C" int LLVMFuzzerInitialize(int*, char***)
{
    CelFuzzInitLogger();
    return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    std::istringstream in(std::string(reinterpret_cast<const char*>(data), size));
    celestia::scripts::ScriptMaps scriptMaps; // fresh per input, as in test/unit/legacy_cmdparser_test.cpp
    celestia::scripts::CommandParser parser(in, scriptMaps);
    auto commands = parser.parse();
    (void)commands;
    return 0;
}
