# set(PART1_LIBRARIES ortools::ortools)
# set(PART2_LIBRARIES ortools::ortools)
set(DAY_SOURCES
    "${AOC_REPO_ROOT}/years/${AOC_YEAR_NAME}/${AOC_DAY_NAME}/common/rack.cc"
)
include("${AOC_REPO_ROOT}/cmake/day.cmake")
