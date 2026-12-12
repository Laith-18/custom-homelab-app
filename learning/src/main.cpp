#include "SystemStats.hpp"
#include "ScopeTimer.hpp"
#include <chrono>
#include <iostream>
#include <thread>

int main() {
    SystemStats stats;

    // First call only stores the starting CPU sample; ignore the result.
    stats.snapshot();

    std::this_thread::sleep_for(std::chrono::seconds(1));

    Snapshot snap;
    {
        ScopeTimer timer("snapshot");
        snap = stats.snapshot();
    }

    std::cout << toJson(snap).dump(2) << "\n";
    return 0;
}
