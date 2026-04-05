#include <iostream>

#include "allocator.h"
#include "runner.h"

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: mem_allocations <NUM_ALLOCATIONS> <NUM_DEALLOCATIONS>\n";
        return EXIT_FAILURE;
    }

    // invariant: allocs >= deallocs.
    int num_deallocs{std::max(1, std::stoi(argv[2]))};
    int num_allocs{std::max({1, std::stoi(argv[1]), num_deallocs})};

    runner simulator(num_allocs, num_deallocs);

    // we don't know the amount of num_allocs,
    // use try catch incase of std::bad_alloc or allocator::bad_dealloc
    try {
        simulator.run();
    } catch (std::exception& e) {
        std::cerr << "caught: " << e.what() << '\n';
        std::cerr << "\tpossibly too much allocations (" << num_allocs << ")\n";
    }
}