#pragma once
#include <filesystem>
#include <string>
#include <vector>


struct Sensor {
    std::string chip;
    std::string label;
    double celsius;
};

const std::vector<Sensor> readSensors(const std::filesystem::path& hwmonRoot = "/sys/class/hwmon");