# Get year and day from the directory hierarchy
get_filename_component(AOC_YEAR_NAME "${CMAKE_CURRENT_SOURCE_DIR}" DIRECTORY)

get_filename_component(AOC_YEAR_NAME "${AOC_YEAR_NAME}" NAME)

get_filename_component(AOC_DAY_NAME "${CMAKE_CURRENT_SOURCE_DIR}" NAME)

set(WHEEL_TARGET "aoc_${AOC_YEAR_NAME}_${AOC_DAY_NAME}_colour_wheel")
add_library(${WHEEL_TARGET} STATIC common/colour_wheel.cc)
target_include_directories(
  ${WHEEL_TARGET}
  PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/common")
target_link_libraries(${WHEEL_TARGET} PUBLIC project_options)

set(DAY_PARTS "")


if(BUILD_TESTING
   AND DAY_PARTS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
  add_subdirectory(tests)
endif()

message(STATUS "Configuring AoC ${AOC_YEAR_NAME} ${AOC_DAY_NAME}")
