#include <cassert>
#include <cmath>
#include <string>
#include <optional>
#include "Parse.hpp"

int main() {
    assert(trim(" hi \n") == "hi");
    assert(trim("") == "");
    assert(parseInt(std::string_view("42")) == 42);
    assert(parseInt(std::string_view(" 42\n")) == 42);
    assert(parseInt(std::string_view("-7")) == -7);
    assert(parseInt(std::string_view("")) == std::nullopt);
    assert(parseInt(std::string_view("4x2")) == std::nullopt);
    assert(parseInt(std::string_view("99999999999999999999")) == std::nullopt);

    const std::string meminfo =
        "MemTotal: 16303224 kB\n"
        "MemFree: 1000000 kB\n"
        "MemAvailable: 9876543 kB\n"
        "garbage line\n"
        "HugePages_Total: 0\n";

    auto map = parseMeminfo(meminfo);
    assert(map.size() == 4);
    assert(map.at("MemTotal") == 16303224);
    assert(map.at("HugePages_Total") == 0);

    auto stats = ramStats(meminfo);
    assert(stats.has_value());
    assert(stats->totalBytes == 16694501376ULL);
    assert(stats->availableBytes == 10113580032ULL);
    assert(std::abs(stats->usedPercent - 39.42) < 0.01);

    assert(!ramStats("MemTotal: 100 kB"));
    assert(!readFile("/no/such/file"));

#ifdef __linux__
    auto real = readFile("/proc/meminfo");
    assert(real.has_value());
    assert(real->find("MemTotal") != std::string::npos);
#endif
    return 0;
}
