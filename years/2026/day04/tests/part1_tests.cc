#include <catch2/catch_test_macros.hpp>
#include <sstream>

#include "solution.hpp"

TEST_CASE("Day 04 Part 1", "[day04][part1]")
{
    SECTION("AOC Example 1")
    {
        std::istringstream input {"rgbrgbrgbr"};
        REQUIRE(SolvePartOne(input) == 3);
    }
    SECTION("AOC Example 2")
    {
        std::istringstream input {"o??v???y"};
        REQUIRE(SolvePartOne(input) == 5);
    }
    SECTION("AOC Example 3")
    {
        std::istringstream input {"??bg?v??"};
        REQUIRE(SolvePartOne(input) == 4);
    }
}
