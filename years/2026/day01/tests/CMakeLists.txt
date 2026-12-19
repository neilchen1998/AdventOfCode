include(FetchContent)

# Try to find Catch2 that is at least 3.8 but the same major version
fetchcontent_declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.8.1
  GIT_SHALLOW TRUE
  FIND_PACKAGE_ARGS 3.8...<4.0 CONFIG)
fetchcontent_makeavailable(Catch2)
if(Catch2_FOUND)
  list(APPEND CMAKE_MODULE_PATH "${CATCH2_DIR}")
else()
  list(APPEND CMAKE_MODULE_PATH "${catch2_SOURCE_DIR}/extras")

endif()

include(Catch)

set(TARGET_NAME "aoc_${AOC_YEAR_NAME}_${AOC_DAY_NAME}_part1_tests")

cmake_path(GET CMAKE_CURRENT_SOURCE_DIR PARENT_PATH PART1_DIR)
cmake_path(APPEND PART1_DIR "part1")

add_executable(${TARGET_NAME} part1_tests.cpp "${PART1_DIR}/solution.cc")

target_include_directories(${TARGET_NAME} PRIVATE "${PART1_DIR}")

target_link_libraries(${TARGET_NAME} PRIVATE Catch2::Catch2WithMain fmt::fmt)
target_link_libraries(${TARGET_NAME} PRIVATE project_options)

catch_discover_tests(${TARGET_NAME} TEST_PREFIX
                     "${AOC_YEAR_NAME}.${AOC_DAY_NAME}.part1.")
