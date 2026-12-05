#include <cassert>
#include <thread>
#include "ScopeTimer.hpp"

int main() {
    {
        ScopeTimer timer("sleep test");
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        assert(timer.elapsed() >= std::chrono::milliseconds(50));
        assert(timer.elapsed() < std::chrono::milliseconds(200));
    }

    {
        ScopeTimer outer("outer");
        {
            ScopeTimer inner("inner");
        }
    }
    return 0;
}
