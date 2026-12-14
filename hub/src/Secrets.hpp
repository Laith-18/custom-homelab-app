#pragma once
#include <string>
#include <filesystem>

std::string loadKey(const std::filesystem::path& keyFile);
std::string redact(const std::string& key);
