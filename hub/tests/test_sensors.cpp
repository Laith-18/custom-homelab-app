#include <cassert>
#include <filesystem>
#include <fstream>
#include "Sensors.hpp"

namespace fs = std::filesystem;

static void writeFile(const fs::path& path, const std::string& text) {
    fs::create_directories(path.parent_path());
    std::ofstream(path) << text;
}

int main() {
    const fs::path root = fs::temp_directory_path() / "fake_hwmon";
    fs::remove_all(root);

    writeFile(root / "hwmon0/name", "k10temp");
    writeFile(root / "hwmon0/temp1_input", "45250");
    writeFile(root / "hwmon0/temp1_label", "Tctl");
    writeFile(root / "hwmon0/temp2_input", "garbage");
    writeFile(root / "hwmon1/name", "amdgpu");
    writeFile(root / "hwmon1/temp1_input", "51000");
    writeFile(root / "hwmon2/temp1_input", "30000");  // no name file: folder skipped

    auto sensors = readSensors(root);
    assert(sensors.size() == 2);

    assert(sensors[0].chip == "amdgpu");
    assert(sensors[0].label == "temp1");
    assert(sensors[0].celsius == 51.0);

    assert(sensors[1].chip == "k10temp");
    assert(sensors[1].label == "Tctl");
    assert(sensors[1].celsius == 45.25);

    assert(readSensors("/no/such/dir").empty());

    fs::remove_all(root);
    return 0;
}
