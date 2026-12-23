cmake_minimum_required(VERSION 3.28)

project(AdventOfCode VERSION 1.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Ensure -std=c++xx instead of -std=g++xx for portability purposes
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile commands
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(CTest)

if(NOT AOC_REPO_ROOT)
  set(AOC_REPO_ROOT "${CMAKE_SOURCE_DIR}"
      CACHE PATH "Root directory of the Advent of Code repository")
endif()

# Advent of Code selectors
set(AOC_YEAR "ALL" CACHE STRING "Year to build")
set(AOC_DAY "ALL" CACHE STRING "Day to build")
set(AOC_PART "ALL" CACHE STRING "Part to build (1, 2, or ALL)")

# Catch2 dependency
include(FetchContent)

# Check if we are at the top level
if(PROJECT_IS_TOP_LEVEL)

  # Set the default build type if not provided
  if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    message(STATUS "No build type specified. Set to 'Release' by default.")
    set(CMAKE_BUILD_TYPE "Release"
        CACHE STRING "Choose the type of build." FORCE)
  endif()

  # Compiler flags
  add_library(project_options INTERFACE)

  # Flags based on the specified build type
  target_compile_options(
    project_options
    INTERFACE
      $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang,AppleClang>:-Wall>
      $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang,AppleClang>:-Wextra>
      $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang,AppleClang>:-Wpedantic>
      # Debug builds
      $<$<AND:$<CONFIG:Debug>,$<COMPILE_LANG_AND_ID:CXX,GNU,Clang,AppleClang>>:-fsanitize=address,undefined;-fno-omit-frame-pointer>
  )

  # Optional flags
  if(PROJECT_NATIVE_OPTIMIZATION)
    target_compile_options(
      project_options
      INTERFACE
        $<$<AND:$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>>,$<CXX_COMPILER_ID:GNU,Clang,AppleClang>>:-march=native>
    )
    message(STATUS "Optimizes for the build machine's CPU")
  endif()

  # Linker flags
  target_link_options(
    project_options
    INTERFACE
      $<$<AND:$<CONFIG:Debug>,$<LINK_LANG_AND_ID:CXX,GNU,Clang,AppleClang>>:-fsanitize=address,undefined>
  )

  # Check if IPO/LTO is supported
  include(CheckIPOSupported)
  check_ipo_supported(RESULT lto_supported OUTPUT error)
  if(lto_supported)
    # Enable LTO specifically for release builds
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE)
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELWITHDEBINFO TRUE)
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_MINSIZEREL TRUE)
    message(STATUS "LTO/IPO is supported and enabled")
  else()
    message(STATUS "LTO/IPO not supported: ${error}")
  endif()

endif()

# FetchContent helps grabbing repos during the configure step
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

add_library(
  aoc_geometry
  STATIC
  EXCLUDE_FROM_ALL "${AOC_REPO_ROOT}/common/geometry/grid_geometry.cc")

target_include_directories(
  aoc_geometry
  PUBLIC "${AOC_REPO_ROOT}/common/geometry")

add_library(
  aoc_algorithm
  STATIC
  EXCLUDE_FROM_ALL "${AOC_REPO_ROOT}/common/algorithm/grid_pathfinding.cc")

target_include_directories(
  aoc_algorithm
  PUBLIC "${AOC_REPO_ROOT}/common/algorithm")

target_link_libraries(aoc_algorithm PRIVATE aoc_geometry)

target_include_directories(aoc_geometry PUBLIC "${AOC_REPO_ROOT}")
target_link_libraries(aoc_geometry PUBLIC fmt::fmt project_options)

# Project directories
add_subdirectory(years)
