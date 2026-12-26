include(FetchContent)

FetchContent_Declare(
  ortools
  GIT_REPOSITORY https://github.com/google/or-tools.git
  GIT_TAG stable
  GIT_SHALLOW TRUE
  FIND_PACKAGE_ARGS CONFIG
)
FetchContent_MakeAvailable(ortools)

set(PART1_LIBRARIES ortools::ortools)
set(PART2_LIBRARIES ortools::ortools)
set(DAY_SOURCES
    "${AOC_REPO_ROOT}/years/${AOC_YEAR_NAME}/${AOC_DAY_NAME}/common/manual.cc"
)
include("${AOC_REPO_ROOT}/cmake/day.cmake")
