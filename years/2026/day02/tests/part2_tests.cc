#include <catch2/catch_test_macros.hpp>
#include <fstream>

#include "solution.hpp"

TEST_CASE("Day 02 Part 2", "[day02][part2]")
{
    SECTION("AOC Example 1")
    {
        std::istringstream input {"vrvbvg"};

        REQUIRE(SolvePartTwo(input) == 33);
    }

    SECTION("AOC Example 2")
    {
        std::istringstream input {"groovyyoyo"};

        REQUIRE(SolvePartTwo(input) == 55);
    }

    SECTION("AOC Example 3")
    {
        std::istringstream input {"roygbvroygbvroygbv"};

        REQUIRE(SolvePartTwo(input) == 103);
    }
}
