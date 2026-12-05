#include <iostream>
#include <string>
#include <chrono>

class ScopeTimer {
public:
    std::chrono::steady_clock::time_point start_time =
        std::chrono::steady_clock::now();
};