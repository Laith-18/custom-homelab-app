#include "SystemStats.hpp"
#include "ScopeTimer.hpp"
#include <iostream>
#include <thread>

int main() {
    //default path
    SystemStats stats = SystemStats();
    ScopeTimer timer("System Stats Collection");

    // Simulate some work
    std::this_thread::sleep_for(std::chrono::seconds(2));

    stats.snapshot();

    //sleep for one second
    std::this_thread::sleep_for(std::chrono::seconds(1));

    Snapshot snap;
    {
        ScopeTimer snapshotTimer("snapshot");
        snap = stats.snapshot();
    }
    std::cout << toJson(snap).dump(2) << "\n";

    return 0;
}