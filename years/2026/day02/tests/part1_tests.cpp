#include "solution.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <sstream>

TEST_CASE("Day 02 Part 1", "[day01][part1]")
{

    SECTION("AOC Example 1")
    {
        std::ifstream input{
            "vrvbvg"

        REQUIRE(SolvePartOne(input) == 33);
    }

    SECTION("AOC Example 2")
    {
        std::ifstream input{
            "groovyyoyo"

        REQUIRE(SolvePartOne(input) == 55);
    }

    SECTION("AOC Example 3")
    {
        std::ifstream input{
            "roygbvroygbvroygbv"

        REQUIRE(SolvePartOne(input) == 103);
    }
}
