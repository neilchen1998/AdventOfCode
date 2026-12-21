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

# Get year and day from the directory hierarchy
get_filename_component(AOC_YEAR_NAME "${CMAKE_CURRENT_SOURCE_DIR}" DIRECTORY)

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
