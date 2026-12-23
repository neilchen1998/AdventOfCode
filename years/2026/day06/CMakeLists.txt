set(PART1_LIBRARIES aoc_geometry)
set(PART2_LIBRARIES aoc_geometry)

include("${AOC_REPO_ROOT}/cmake/eigen.cmake")
set(DAY_SOURCES
    "${AOC_REPO_ROOT}/years/${AOC_YEAR_NAME}/${AOC_DAY_NAME}/common/network_graph.cc"
)
include("${AOC_REPO_ROOT}/cmake/day.cmake")
