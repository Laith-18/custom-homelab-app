#pragma once

#include "Cpu.hpp"
#include "Sensors.hpp"
#include "Disk.hpp"
#include "Parse.hpp"
#include <nlohmann/json.hpp>
#include <optional>
#include <vector>
#include <mutex>



struct Snapshot {
    double cpuPercent{};                // always has a value (0.0 if unknown)
    std::optional<RamStats> ram;        // might be missing
    std::vector<Sensor> temps;          // empty vector already means "none"
    std::optional<DiskStats> disk;      // might be missing
    std::optional<std::uint64_t> uptimeSecs;
};

class SystemStats {
    private:
        std::mutex mutex_;
        std::filesystem::path procRoot_;
        std::filesystem::path hwmonRoot_;
        std::filesystem::path diskMount_;
        std::optional<CpuTimes> lastCpu_;

    public:
        explicit SystemStats(const std::filesystem::path& procRoot = "/proc",
                             const std::filesystem::path& hwmonRoot = "/sys/class/hwmon",
                             const std::filesystem::path& diskMount = "/");

        Snapshot snapshot(); 
    };
    
nlohmann::json toJson(const Snapshot& snap);



        
