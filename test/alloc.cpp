#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include "allocator.h"

TEST_CASE("Basic alloc", "[alloc]" ) {
    allocator ff(allocator::strategy::FIRST_FIT);
    allocator bf(allocator::strategy::BEST_FIT);
    allocator wf(allocator::strategy::WORST_FIT);

    struct person_t {
        std::string name;
        int age;

        std::string hello() {
            return "hi, my name is " + name;
        }
    };

    SECTION("int alloc") {
        ff.alloc<int>();
        bf.alloc<int>();
        wf.alloc<int>();
    }

    SECTION("benchmark int alloc, first fit") {
        ff.alloc<int>();
    }

    SECTION("benchmark int alloc, worst fit") {
        wf.alloc<int>();
    }

    SECTION("benchmark int alloc, best fit") {
        bf.alloc<int>();
    }

    SECTION("double alloc") {
        auto ff_res{ff.alloc<double>()};
        auto bf_res{bf.alloc<double>()};
        auto wf_res{wf.alloc<double>()};
    }

    SECTION("person_t alloc") {
        auto ff_res{ff.alloc<person_t>()};
        auto bf_res{bf.alloc<person_t>()};
        auto wf_res{wf.alloc<person_t>()};

        ff_res->name = "john";
        CHECK(ff_res->name == "john");
        CHECK(ff_res->hello() == "hi, my name is john");

        CHECK(bf_res->hello() == "hi, my name is ");
        CHECK(wf_res->hello() == "hi, my name is ");
    }

    BENCHMARK("benchmark person_t alloc, first fit") {
        ff.alloc<person_t>();
    };

    BENCHMARK("benchmark person_t alloc, worst fit") {
        wf.alloc<person_t>();
    };

    BENCHMARK("benchmark person_t alloc, best fit") {
        bf.alloc<person_t>();
    };
}