#include <catch2/catch_test_macros.hpp>
#include <fstream>

#include "solution.hpp"

TEST_CASE("Day 03 Part 2", "[day03][part2]")
{
    SECTION("AOC Example 1")
    {
        // clang-format off
        std::istringstream input {
            R"(#..#..#
.......
.......
#..#..#
.......
.......
#..#..#)"};
        // clang-format on

        REQUIRE(SolvePartTwo(input) == 6);
    }

    SECTION("AOC Example 2")
    {
        // clang-format off
        std::istringstream input {
            R"(#.###
.##.#
##.##
.#.#.
.##.#)"};
        // clang-format on

        REQUIRE(SolvePartTwo(input) == 5);
    }

    SECTION("AOC Example 3")
    {
        // clang-format off
        std::istringstream input {
            R"(#######
#######
#######
#######
#######
#######
#######)"};
        // clang-format on

        REQUIRE(SolvePartTwo(input) == 196);
    }
}
