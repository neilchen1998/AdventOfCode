string(REGEX REPLACE "^0+" "" _aoc_day_num "${AOC_DAY}")

foreach(DAY_DIR IN LISTS DAY_DIRECTORIES)
  if(NOT IS_DIRECTORY "${DAY_DIR}")
    continue()
  endif()

  get_filename_component(DAY_NAME "${DAY_DIR}" NAME)

  string(REGEX MATCH "^day(0[1-9]|[12][0-9])$" _match "${DAY_NAME}")
  if(NOT _match)
    continue()
  endif()

  string(REGEX REPLACE "^0+" "" DAY_NUMBER "${CMAKE_MATCH_1}")

  if(AOC_DAY STREQUAL "ALL" OR _aoc_day_num STREQUAL DAY_NUMBER)
    add_subdirectory("${DAY_NAME}")
  endif()
endforeach()
