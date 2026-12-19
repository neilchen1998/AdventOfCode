# Get year and day from the directory hierarchy
get_filename_component(AOC_YEAR_NAME "${CMAKE_CURRENT_SOURCE_DIR}" DIRECTORY)

get_filename_component(AOC_YEAR_NAME "${AOC_YEAR_NAME}" NAME)

get_filename_component(AOC_DAY_NAME "${CMAKE_CURRENT_SOURCE_DIR}" NAME)

add_subdirectory(part1)
add_subdirectory(part2)

if(BUILD_TESTING)
  add_subdirectory(tests)
endif()

message(STATUS "Configuring AoC ${AOC_YEAR_NAME} ${AOC_DAY_NAME}")
