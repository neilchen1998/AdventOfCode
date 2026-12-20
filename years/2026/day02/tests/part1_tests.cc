#include <catch2/catch_test_macros.hpp>
#include <sstream>

#include "solution.hpp"

TEST_CASE("Day 02 Part 1", "[day02][part1]")
{

    SECTION("AOC Example 1")
    {
        std::istringstream input {"roygbv"};

        REQUIRE(SolvePartOne(input) == 11);
    }

    SECTION("AOC Example 2")
    {
        std::istringstream input {"vbgyor"};

        REQUIRE(SolvePartOne(input) == 30);
    }

    SECTION("AOC Example 3")
    {
        std::istringstream input {"vvvvvv"};

        REQUIRE(SolvePartOne(input) == 35);
    }
}
