#pragma once
#include <chrono>
#include <iostream>
#include <string>
#include <utility>

class ScopeTimer {
private:
    std::string label_;
    std::chrono::steady_clock::time_point start_;

public:
    explicit ScopeTimer(std::string label)
        : label_(std::move(label)), start_(std::chrono::steady_clock::now()) {}

    // Copying a timer would be a bug: the copy and the original would each run a
    // destructor, so the same timing would be reported twice (and the copy's clock
    // would be measuring a different scope). One timer, one report.
    ScopeTimer(const ScopeTimer&) = delete;
    ScopeTimer& operator=(const ScopeTimer&) = delete;

    std::chrono::milliseconds elapsed() const {
        return std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - start_);
    }

    ~ScopeTimer() {
        std::cerr << "[timer] " << label_ << " took " << elapsed().count() << " ms\n";
    }
};
