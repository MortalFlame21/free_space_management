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
        auto ff_res{ff.alloc<int>()};
        auto bf_res{bf.alloc<int>()};
        auto wf_res{wf.alloc<int>()};

        *ff_res = 42069;
        *bf_res = 676767;
        *wf_res = 2180085;

        CHECK(*ff_res == 42069);
        CHECK(*bf_res == 676767);
        CHECK(*wf_res == 2180085);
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
        REQUIRE_NOTHROW(ff.alloc<double>());
        REQUIRE_NOTHROW(bf.alloc<double>());
        REQUIRE_NOTHROW(wf.alloc<double>());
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