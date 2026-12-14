#include "Disk.hpp"
#include "Parse.hpp"
#include <filesystem>
#include <optional>


std::optional<DiskStats> diskStats(const std::filesystem::path& mount) {

    std::error_code ec;
    auto space = std::filesystem::space(mount, ec);

    if (ec) {
        return std::nullopt;
    }

    DiskStats stats;
    stats.totalBytes = space.capacity;
    stats.availableBytes = space.available;

    // Same formula as df: used / (used + available), where used = capacity - free.
    auto used = space.capacity - space.free;
    if (used + space.available == 0) {
        stats.usedPercent = 0.0;
    } else {
        stats.usedPercent = static_cast<double>(used)
                            / static_cast<double>(used + space.available) * 100.0;
    }

    return stats;

}

std::optional<std::uint64_t> parseUptimeSecs(const std::string& text) {
    
    // The first number ends at the first '.' or space (or the text's end if neither exists).
    std::string::size_type pos = text.find_first_of(". ");
    std::string piece = text.substr(0, pos);   // npos means "to the end"

    auto seconds = parseInt(std::string_view(piece));
    if (!seconds || *seconds < 0) {
        return std::nullopt;
    }

    return static_cast<std::uint64_t>(*seconds);
}
