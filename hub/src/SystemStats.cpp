#include "SystemStats.hpp"

SystemStats::SystemStats(const std::filesystem::path& procRoot, const std::filesystem::path& hwmonRoot, const std::filesystem::path& diskMount)
    : procRoot_(procRoot), hwmonRoot_(hwmonRoot), diskMount_(diskMount) {
}

Snapshot SystemStats::snapshot() {
    std::scoped_lock<std::mutex> lock(mutex_);
    Snapshot snap;
    //snapshot: create a Snapshot and set cpuPercent to 0.0
    snap.cpuPercent = 0.0;

    // CPU %: compare this sample with the one from the previous call (no sleeping).
    auto statText = readFile(procRoot_ / "stat");
    if (statText) {
        auto sample = parseCpuLine(*statText);
        if (sample) {
            if (lastCpu_) {
                snap.cpuPercent = cpuPercent(*lastCpu_, *sample);
            }
            lastCpu_ = sample;
        }
    }

    auto meminfo = readFile(procRoot_ / "meminfo");
    if (meminfo) {
        snap.ram = ramStats(*meminfo);
    }

    snap.temps = readSensors(hwmonRoot_);

    snap.disk = diskStats(diskMount_);

    auto uptimeText = readFile(procRoot_ / "uptime");
    if (uptimeText) {
        snap.uptimeSecs = parseUptimeSecs(*uptimeText);
    }

    return snap;
}


nlohmann::json toJson(const Snapshot& snap) {
    nlohmann::json j = nlohmann::json::object();

    j["cpu"] = {{"percent", snap.cpuPercent}};

    if (snap.ram) {
        j["ram"] = {
            {"totalBytes", snap.ram->totalBytes},
            {"availableBytes", snap.ram->availableBytes},
            {"usedPercent", snap.ram->usedPercent}
        };
    } else {
        j["ram"] = nullptr;
    }

    j["temps"] = nlohmann::json::array();
    for (const auto& sensor : snap.temps) {
        j["temps"].push_back({
            {"chip", sensor.chip},
            {"label", sensor.label},
            {"celsius", sensor.celsius}
        });
    }

    if (snap.disk) {
        j["disk"] = {
            {"totalBytes", snap.disk->totalBytes},
            {"availableBytes", snap.disk->availableBytes},
            {"usedPercent", snap.disk->usedPercent}
        };
    } else {
        j["disk"] = nullptr;
    }

    if (snap.uptimeSecs) {
        j["uptimeSecs"] = *snap.uptimeSecs;
    } else {
        j["uptimeSecs"] = nullptr;
    }

    return j;
}
