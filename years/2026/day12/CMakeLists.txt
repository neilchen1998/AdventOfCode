set(PART1_LIBRARIES aoc_geometry aoc_algorithm)
set(DAY_SOURCES
    "${AOC_REPO_ROOT}/years/${AOC_YEAR_NAME}/${AOC_DAY_NAME}/common/room_model.cc"
)
include("${AOC_REPO_ROOT}/cmake/day.cmake")
