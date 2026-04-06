#pragma once

#include <algorithm>
#include <chrono>
#include <random>
#include <ranges>
#include <stack>
#include <unordered_map>
#include <vector>

inline std::random_device rd{};
inline std::mt19937 mt{rd()};

namespace cno = std::chrono;
using clk = std::chrono::steady_clock;

class runner {
public:
    runner(int num_allocs, int num_deallocs);
    void run();

private:
    enum class instruction { ALLOC, DEALLOC };

    void run_strategy(allocator::strategy s);
    void print_strategy(allocator::strategy s, clk::duration d);

    const char* to_string(instruction i);

    int num_allocs_{};
    int num_deallocs_{};
    std::vector<instruction> calls_{}; // sz = num_allocs_ + num_deallocs_
    std::unordered_map<allocator::strategy, clk::duration> times_{};
};