#pragma once
#include <string>
#include <optional>
#include <string_view>
#include <cstdint>
#include <filesystem>
#include <unordered_map>

struct RamStats {
    std::uint64_t totalBytes;
    std::uint64_t availableBytes;
    double usedPercent;
};

std::optional<std::string> readFile(const std::filesystem::path& path);
std::unordered_map<std::string, long long> parseMeminfo(const std::string& text);

std::optional<RamStats> ramStats(const std::string& text);

std::string_view trim(const std::string_view& str);
std::string_view parseInt(const std::optional<int>& value);
std::optional<long long> parseInt(std::string_view s);
