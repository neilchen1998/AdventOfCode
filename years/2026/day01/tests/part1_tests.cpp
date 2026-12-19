#include "solution.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <sstream>

TEST_CASE("Day 01 Part 1", "[day01][part1]")
{
    SECTION("Finds the three most frequent numbers")
    {
        std::istringstream input{
            "1 1 1 2 2 3 4 4 4 4"
        };

        REQUIRE(SolvePartOne(input) == 8);
    }

    SECTION("Handles fewer than three unique numbers")
    {
        std::istringstream input{
            "5 5 5 10 10"
        };

        REQUIRE(SolvePartOne(input) == 50);
    }

    SECTION("AOC Example")
    {
        std::ifstream input{
            AOC_EXAMPLE_FILE
        };

        REQUIRE(input.is_open());

        REQUIRE(SolvePartOne(input) == 186276);
    }
}
