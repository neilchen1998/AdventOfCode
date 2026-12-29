set(DAY_SOURCES
    "${AOC_REPO_ROOT}/years/${AOC_YEAR_NAME}/${AOC_DAY_NAME}/common/farm.cc")
include("${AOC_REPO_ROOT}/cmake/day.cmake")
# target_compile_definitions(
#   aoc_2025_day11_part1_tests
#   PRIVATE
#     AOC_EXAMPLE_FILE_1="${AOC_DAY_DIR}/tests/example/${AOC_DAY_NAME}_1.txt")
# target_compile_definitions(
#   aoc_2025_day11_part2_tests
#   PRIVATE
#     AOC_EXAMPLE_FILE_2="${AOC_DAY_DIR}/tests/example/${AOC_DAY_NAME}_2.txt")
