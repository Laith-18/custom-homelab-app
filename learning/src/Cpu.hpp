#pragma once
#include <cstdint>
#include <optional>
#include <string>

struct CpuTimes {
    std::uint64_t user{};
    std::uint64_t nice{};
    std::uint64_t system{};
    std::uint64_t idle{};
    std::uint64_t iowait{};
    std::uint64_t irq{};
    std::uint64_t softirq{};
    std::uint64_t steal{};

    std::uint64_t idleAll() const;
    std::uint64_t total() const;
};


std::optional<CpuTimes> parseCpuLine(const std::string& text);
double cpuPercent(const CpuTimes& before, const CpuTimes& after);

