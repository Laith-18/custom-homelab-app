#pragma once
#include <string>
#include <optional>
#include <string_view>

std::string_view trim(const std::string_view& str);
std::string_view parseInt(const std::optional<int>& value);std::optional<long long> parseInt(std::string_view s);
