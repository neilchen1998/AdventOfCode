#include "solution.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <sstream>

TEST_CASE("Day 01 Part 2", "[day01][part2]")
{
    SECTION("AOC Example")
    {
        std::ifstream input{
            AOC_EXAMPLE_FILE
        };

        REQUIRE(input.is_open());

        REQUIRE(SolvePartTwo(input) == 193050);
    }
}
