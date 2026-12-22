#include <catch2/catch_test_macros.hpp>
#include <sstream>

#include "solution.hpp"

TEST_CASE("Day 03 Part 1", "[day03][part1]")
{

    SECTION("AOC Example 1")
    {
        std::istringstream input {
            R"(#...#
                .....
                .....
                .....
                #...#)"};

        // REQUIRE(SolvePartOne(input) == 1);
    }

    SECTION("AOC Example 2")
    {
        std::istringstream input {
            R"(#...#
                .....
                ..#.#
                .....
                #.#.#)"};

        // REQUIRE(SolvePartOne(input) == 5);
    }

    SECTION("AOC Example 3")
    {
        std::istringstream input {
            R"(#####
                #####
                #####
                #####
                #####)"};

        // REQUIRE(SolvePartOne(input) == 30);
    }
}
