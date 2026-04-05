#include <iostream>

#include "allocator.h"
#include "runner.h"

runner::runner(int num_allocs, int num_deallocs)
    : num_allocs_{num_allocs}, num_deallocs_{num_deallocs},
      calls_(num_allocs + num_deallocs, instruction::ALLOC) {
    namespace rng = std::ranges;

    // being randomised we should double check for valid deallocs.
    rng::fill_n(calls_.begin(), num_deallocs, instruction::DEALLOC);
    rng::shuffle(calls_, mt);
}

void runner::run() {
    using stgy = allocator::strategy;

    std::cout << "running simulation:\n";

    for (int s{}; s < static_cast<int>(stgy::MAX); ++s) {
        auto strategy{static_cast<stgy>(s)};
        std::cout << allocator::to_string(strategy) << ":\n";
        auto t0{clk::now()};

        run_strategy(strategy);
        print_strategy(strategy, t0, clk::now());
    }
}

void runner::run_strategy(allocator::strategy s) {
    std::stack<int*> alloc_st{};
    allocator a(s); // create a new allocator per run

    for (const auto& c : calls_) {
        std::cout << '\t' << to_string(c) << '\n';

        try {
            switch (c) {
            case instruction::ALLOC:
                alloc_st.push(a.alloc<int>());
                break;
            case instruction::DEALLOC:
                if (alloc_st.empty()) // just throw
                    throw allocator::bad_dealloc();

                a.dealloc(alloc_st.top());
                alloc_st.pop();
                break;
            default:
                break;
            }
        } catch (allocator::bad_dealloc& e) {
            std::cerr << "\tcaught: " << e.what() << '\n'
                      << "\t\tlikely double free. continuing.\n";
        } catch (std::exception& e) {
            throw; // rethrow the likely std::bad_alloc
        }
    }
}

// invariant t0 < t1, we assume this
void runner::print_strategy(allocator::strategy s, clk::time_point t0,
                            clk::time_point t1) {
    auto d{t0 - t1};
    std::cout << allocator::to_string(s) << '\n'
              << '\t' << cno::duration_cast<cno::nanoseconds>(d) << '\n'
              << '\t' << cno::duration_cast<cno::microseconds>(d) << '\n'
              << '\t' << cno::duration_cast<cno::milliseconds>(d) << '\n'
              << '\t' << cno::duration_cast<cno::seconds>(d) << '\n';
}

const char* runner::to_string(instruction i) {
    switch(i) {
    case instruction::ALLOC:
        return "alloc";
    case instruction::DEALLOC:
        return "dealloc";
    default:
        return "unknown";
    }
}