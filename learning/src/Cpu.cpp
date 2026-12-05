#include "Cpu.hpp"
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
    auto totalDiff = after.total() - before.total();
    auto idleDiff = after.idleAll() - before.idleAll();

    if (totalDiff == 0) {
        return 0.0;
    }

    return (static_cast<double>(totalDiff - idleDiff) / static_cast<double>(totalDiff)) * 100.0;
}