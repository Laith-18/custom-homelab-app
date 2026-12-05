#include "Parse.hpp"
#include <charconv>
#include <optional>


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
