if(NOT AOC_PART STREQUAL "1")
  fetchcontent_declare(
    bill
    GIT_REPOSITORY https://github.com/lsils/bill.git
    GIT_TAG 8b0175ecb4a9c619d833dcc9bf48c52bb98f7267
    SOURCE_SUBDIR include)
  fetchcontent_makeavailable(bill)
  add_library(glucose INTERFACE)
  target_include_directories(
    glucose
    SYSTEM
    INTERFACE "${bill_SOURCE_DIR}/include")
  set(PART2_LIBRARIES glucose)
endif()

set(DAY_SOURCES
    "${AOC_REPO_ROOT}/years/${AOC_YEAR_NAME}/${AOC_DAY_NAME}/common/pipe_puzzle.cc"
)
include("${AOC_REPO_ROOT}/cmake/day.cmake")
