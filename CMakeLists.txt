
cmake_minimum_required(VERSION 3.28)

project(AdventOfCode VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

# Advent of Code selectors
set(AOC_YEAR "ALL" CACHE STRING "Year to build")
set(AOC_DAY "ALL" CACHE STRING "Day to build")
set(AOC_PART "ALL" CACHE STRING "Part to build (1, 2, or ALL)")

# Catch2 dependency
include(FetchContent)

# All required packages will be downloaded automatically if unavailable
fetchcontent_declare(
  fmt
  GIT_REPOSITORY https://github.com/fmtlib/fmt.git
  GIT_TAG 11.2.0
  GIT_SHALLOW TRUE
  FIND_PACKAGE_ARGS CONFIG 11.0...<13.0)
fetchcontent_makeavailable(fmt)

fetchcontent_declare(
  spdlog
  GIT_REPOSITORY https://github.com/gabime/spdlog.git
  GIT_TAG v1.15.3
  FIND_PACKAGE_ARGS CONFIG 1.15.3)
fetchcontent_makeavailable(spdlog)

# Project directories
# add_subdirectory(common)
add_subdirectory(years)
