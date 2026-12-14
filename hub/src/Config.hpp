#pragma once

#include <string>
#include <filesystem>

struct Config {
    std::string bindAddress = "127.0.0.1";
    int port = 8787;
    std::string hermesUrl = "http://127.0.0.1:8642";
    std::filesystem::path keyFile;
};

std::filesystem::path defaultConfigDir();
Config loadConfig(const std::filesystem::path& configDir);
