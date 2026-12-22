#include <catch2/catch_test_macros.hpp>
#include <sstream>

#include "solution.hpp"

TEST_CASE("Day 03 Part 1", "[day03][part1]")
{

    SECTION("AOC Example 1")
    {
        // clang-format off
        std::istringstream input {
            R"(#...#
.....
.....
.....
#...#)"};
        // clang-format on

        REQUIRE(SolvePartOne(input) == 1);
    }

    SECTION("AOC Example 2")
    {
        // clang-format off
        std::istringstream input {
            R"(#.#.#
.....
#.#.#
.....
#.#.#)"};
        // clang-format on

        REQUIRE(SolvePartOne(input) == 5);
    }

    SECTION("AOC Example 3")
    {
        // clang-format off
        std::istringstream input {
            R"(#####
#####
#####
#####
#####)"};
        // clang-format on

        REQUIRE(SolvePartOne(input) == 30);
    }
}
