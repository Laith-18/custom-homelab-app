#include <cassert>
#include <cmath>
#include "Cpu.hpp"

int main() {
    auto before = parseCpuLine("cpu 100 0 100 800 0 0 0 0\ncpu0 1 2 3 4 5 6 7 8\n");
    assert(before.has_value());
    assert(before->user == 100);
    assert(before->idle == 800);
    assert(before->total() == 1000);

    assert(!parseCpuLine("intr 1 2 3"));
    assert(!parseCpuLine("cpu 1 2 3"));

    auto after = parseCpuLine("cpu 150 0 150 900 0 0 0 0");
    assert(after.has_value());
    assert(std::abs(cpuPercent(*before, *after) - 50.0) < 1e-9);
    assert(cpuPercent(*before, *before) == 0.0);
    assert(cpuPercent(*after, *before) == 0.0);
    return 0;
}
