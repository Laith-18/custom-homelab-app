#pragma once
#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>

struct DiskStats {
    std::uint64_t totalBytes{};
    std::uint64_t availableBytes{};
    double usedPercent{};
};

std::optional<DiskStats> diskStats(const std::filesystem::path& mount);
std::optional<std::uint64_t> parseUptimeSecs(const std::string& text);
