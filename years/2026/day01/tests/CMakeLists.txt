include(FetchContent)

# Try to find Catch2 that is at least 3.8 but the same major version
find_package(Catch2 CONFIG 3.8...<4.0 QUIET)
if(Catch2_FOUND)
  message(STATUS "Found Catch2 version: ${Catch2_VERSION}")
else()
  message(
    STATUS
      "Catch2 could not be found or version is too old, downloading via FetchContent..."
  )
  fetchcontent_declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.8.1
    GIT_SHALLOW TRUE)
  fetchcontent_makeavailable(Catch2)
endif()

include(Catch)

set(TARGET_NAME "aoc_${AOC_YEAR_NAME}_${AOC_DAY_NAME}_part1_tests")

add_executable(${TARGET_NAME} part1_tests.cpp ../part1/solution.cc)

target_include_directories(${TARGET_NAME} PRIVATE ../part1)

target_link_libraries(${TARGET_NAME} PRIVATE Catch2::Catch2WithMain)

catch_discover_tests(${TARGET_NAME} TEST_PREFIX
                     "${AOC_YEAR_NAME}.${AOC_DAY_NAME}.part1.")
