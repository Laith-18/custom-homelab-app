#include "Config.hpp"

#include <cstdlib>
#include <fstream>
#include <optional>
#include <string>
#include <stdexcept>

#include <nlohmann/json.hpp>

std::filesystem::path defaultConfigDir() {
    const char* var = std::getenv("HOME");

    if (var == nullptr) {
        throw std::runtime_error("Environment variable HOME is not set");
    }

    return std::filesystem::path(var) / ".config" / "hub";
}

Config loadConfig(const std::filesystem::path& configDir) {
    Config config;

    try{
    std::filesystem::exists(configDir / "hermes.key");
    config.keyFile = configDir / "hermes.key";
    } catch (const std::exception& e) {
        throw std::runtime_error("Failed to check for hermes.key file: " + std::string(e.what()));
    }

    const auto configFile = configDir / "config.json";
    std::ifstream in(configFile);
    if (!in) {
        // No config file: fall back to the defaults.
        return config;
    }

    // allow_exceptions = false: bad JSON yields a "discarded" value instead of throwing.
    nlohmann::json json = nlohmann::json::parse(in, nullptr, false);
    if (json.is_discarded() || !json.is_object()) {
        throw std::runtime_error("Invalid JSON in " + configFile.string());
    }

    // Reads a string field if present; throws naming the field if it isn't a string.
    auto readString = [&json](const char* name) -> std::optional<std::string> {
        auto it = json.find(name);
        if (it == json.end()) {
            return std::nullopt;
        }
        if (!it->is_string()) {
            throw std::runtime_error(std::string("Config field '") + name + "' must be a string");
        }
        return it->get<std::string>();
    };

    if (auto v = readString("bindAddress")) {
        config.bindAddress = *v;
    }
    if (auto v = readString("hermesUrl")) {
        config.hermesUrl = *v;
    }
    if (auto v = readString("keyFile")) {
        config.keyFile = std::filesystem::path(*v);
    }

    if (auto it = json.find("port"); it != json.end()) {
        if (!it->is_number_integer()) {
            throw std::runtime_error("Config field 'port' must be an integer");
        }
        const auto port = it->get<long long>();
        if (port < 1 || port > 65535) {
            throw std::runtime_error("Config field 'port' must be between 1 and 65535");
        }
        config.port = static_cast<int>(port);
    }

    return config;
}