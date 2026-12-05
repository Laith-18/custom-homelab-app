#pragma once
#include <iostream>
#include <string>
#include <chrono>
#include <utility>

class ScopeTimer {
private:

    std::string label;
    std::chrono::steady_clock::time_point start_time;

public:

    explicit ScopeTimer(std::string label)
        : label(std::move(label)), 
        start_time(std::chrono::steady_clock::now()) {}

    ScopeTimer(const ScopeTimer&) = delete;             // copy constructor
    ScopeTimer& operator=(const ScopeTimer&) = delete;  // copy assignment operator


    ~ScopeTimer() {
        std::cout << label << ": " << elapsed().count() << " ms" << std::endl;
        std::cout << "[ScopeTimer] " << label << " took " << elapsed().count() << " ms" << std::endl;
    }

    const std::chrono::milliseconds elapsed() const {
        return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start_time);
    }









};



