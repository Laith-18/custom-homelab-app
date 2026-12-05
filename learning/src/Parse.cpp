#include "Parse.hpp"
#include <charconv>
#include <optional>
#include <fstream>
#include <sstream>


std::string_view trim(const std::string_view& str) {

    size_t start=0;
    size_t end=str.size();

    if (str.find_first_not_of(" \t\n\r") == std::string_view::npos) {
        return std::string_view();
    }

    start = str.find_first_not_of(" \t\n\r");
    end = str.find_last_not_of(" \t\n\r");

    return str.substr(start, end - start + 1);
}

std::string_view parseInt(const std::optional<int>& value) {
    if (!value.has_value()) {
        return std::string_view();
    }

    static thread_local char buffer[12]; // Enough to hold the string representation of an int
    auto [ptr, ec] = std::to_chars(buffer, buffer + sizeof(buffer), *value);
    if (ec == std::errc()) {
        return std::string_view(buffer, ptr - buffer);
    } else {
        return std::string_view();
    }
}

std::optional<long long> parseInt(std::string_view s) {
    s = trim(s);
    long long value = 0;
    auto result = std::from_chars(s.data(), s.data() + s.size(), value);

    if (result.ec != std::errc()) {
        return std::nullopt;  // not a number, or out of range
    }
    if (result.ptr != s.data() + s.size()) {
        return std::nullopt;  // trailing characters, e.g. "12abc"
    }
    return value;
}

std::optional<std::string> readFile(const std::filesystem::path& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return std::nullopt;
    }

    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();

}

std::unordered_map<std::string, long long> parseMeminfo(const std::string& text) {
    std::unordered_map<std::string, long long> result;
    std::istringstream in(text);
    std::string line;

    while (std::getline(in, line)) {
        auto colon = line.find(':');
        if (colon == std::string::npos) {
            continue;
        }

        // Copy the key into a std::string: a view into `line` dies when `line` changes.
        std::string key(trim(std::string_view(line).substr(0, colon)));

        std::string_view value = trim(std::string_view(line).substr(colon + 1));
        if (value.ends_with("kB")) {
            value.remove_suffix(2);
            value = trim(value);
        }

        auto number = parseInt(value);
        if (number) {
            result[key] = *number;
        }
    }
    return result;
}

std::optional<RamStats> ramStats(const std::string& text) {
    auto meminfo = parseMeminfo(text);
    auto total = meminfo.find("MemTotal");
    auto available = meminfo.find("MemAvailable");
    if (total == meminfo.end() || available == meminfo.end() || total->second <= 0) {
        return std::nullopt;
    }

    RamStats stats;
    stats.totalBytes = static_cast<std::uint64_t>(total->second * 1024);
    stats.availableBytes = static_cast<std::uint64_t>(available->second * 1024);
    stats.usedPercent = static_cast<double>(total->second - available->second)
                        / static_cast<double>(total->second) * 100.0;
    return stats;
}
