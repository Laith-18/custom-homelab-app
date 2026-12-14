#include "Config.hpp"

#include <cstdlib>
#include <stdexcept>

std::filesystem::path defaultConfigDir() {
    const char* var = std::getenv("HOME");

    if (var == nullptr) {
        throw std::runtime_error("Environment variable HOME is not set");
    }

    return std::filesystem::path(var) / ".config" / "hub";
}
