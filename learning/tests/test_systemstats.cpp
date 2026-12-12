#include <cassert>
#include <cmath>
#include <filesystem>
#include <fstream>
#include "SystemStats.hpp"

namespace fs = std::filesystem;

static void writeFile(const fs::path& path, const std::string& text) {
    fs::create_directories(path.parent_path());
    std::ofstream(path) << text;
}

// Same tree as the P5 sensors test.
static void buildFakeHwmon(const fs::path& root) {
    fs::remove_all(root);
    writeFile(root / "hwmon0/name", "k10temp");
    writeFile(root / "hwmon0/temp1_input", "45250");
    writeFile(root / "hwmon0/temp1_label", "Tctl");
    writeFile(root / "hwmon0/temp2_input", "garbage");
    writeFile(root / "hwmon1/name", "amdgpu");
    writeFile(root / "hwmon1/temp1_input", "51000");
    writeFile(root / "hwmon2/temp1_input", "30000");  // no name file: skipped
}

int main() {
    const fs::path procRoot = fs::temp_directory_path() / "fake_proc";
    const fs::path hwmonRoot = fs::temp_directory_path() / "fake_hwmon";

    fs::remove_all(procRoot);
    fs::create_directories(procRoot);
    writeFile(procRoot / "stat", "cpu 100 0 100 800 0 0 0 0\n");
    writeFile(procRoot / "meminfo",
              "MemTotal: 16303224 kB\n"
              "MemFree: 1000000 kB\n"
              "MemAvailable: 9876543 kB\n"
              "garbage line\n"
              "HugePages_Total: 0\n");
    writeFile(procRoot / "uptime", "273120.55 1093200.12\n");
    buildFakeHwmon(hwmonRoot);

    SystemStats stats(procRoot, hwmonRoot, "/");

    // First snapshot: no earlier sample, so 0.0.
    assert(stats.snapshot().cpuPercent == 0.0);

    // Second snapshot with the "after" line.
    writeFile(procRoot / "stat", "cpu 150 0 150 900 0 0 0 0\n");
    auto snap = stats.snapshot();
    assert(std::abs(snap.cpuPercent - 50.0) < 1e-9);

    auto j = toJson(snap);
    assert(j["ram"]["totalBytes"] == 16694501376ULL);
    assert(j["uptimeSecs"] == 273120);
    assert(j["temps"].size() == 2);

    // No meminfo: ram becomes null.
    fs::remove(procRoot / "meminfo");
    auto j2 = toJson(stats.snapshot());
    assert(j2["ram"].is_null());

    fs::remove_all(procRoot);
    fs::remove_all(hwmonRoot);
    return 0;
}
