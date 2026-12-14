#include "Cpu.hpp"
#include <algorithm>
#include <sstream>

std::uint64_t CpuTimes::idleAll() const {
    return idle + iowait;
}

std::uint64_t CpuTimes::total() const {
    return user + nice + system + idle + iowait + irq + softirq + steal;
}

std::optional<CpuTimes> parseCpuLine(const std::string& text) {
    std::istringstream in(text);
    std::string line;

    while (std::getline(in, line)) {
        // The aggregate line looks like "cpu  user nice system idle iowait irq softirq steal ..."
        // ("cpu0", "cpu1", ... are per-core lines, so require the space after "cpu").
        if (!line.starts_with("cpu ")) {
            continue;
        }

        std::istringstream fields(line.substr(4));
        CpuTimes t;
        if (fields >> t.user >> t.nice >> t.system >> t.idle
                   >> t.iowait >> t.irq >> t.softirq >> t.steal) {
            return t;
        }
        return std::nullopt;  // found the line but it was malformed
    }
    return std::nullopt;  // no aggregate cpu line
}

double cpuPercent(const CpuTimes& before, const CpuTimes& after) {
    auto beforeTotal = before.total();
    auto afterTotal  = after.total();
    auto beforeIdle  = before.idleAll();
    auto afterIdle   = after.idleAll();

    // Check first: unsigned subtraction can't go negative, it wraps to a huge number.
    if (afterTotal <= beforeTotal || afterIdle < beforeIdle) {
        return 0.0;
    }

    auto totalDiff = static_cast<double>(afterTotal - beforeTotal);
    auto idleDiff  = static_cast<double>(afterIdle - beforeIdle);

    return std::clamp((1.0 - idleDiff / totalDiff) * 100.0, 0.0, 100.0);
}
