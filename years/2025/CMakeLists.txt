# Get year and day from the directory hierarchy
get_filename_component(AOC_YEAR_NAME "${CMAKE_CURRENT_SOURCE_DIR}" NAME)

string(REGEX REPLACE "^0+" "" _aoc_day_num "${AOC_DAY}")

#  Finds all files and directories whose names start with 'day'
# in the current source directory
file(GLOB DAY_DIRECTORIES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/day*")

# Loop through all the subdirectories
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
    set(AOC_DAY_NAME "${DAY_NAME}")
    add_subdirectory("${DAY_DIR}")
  endif()
endforeach()
