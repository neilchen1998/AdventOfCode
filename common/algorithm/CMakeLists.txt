file(
  GLOB ALGORITHM_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cc")

add_library(aoc_algorithm STATIC ${ALGORITHM_SOURCES})

target_include_directories(aoc_algorithm PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

target_link_libraries(
  aoc_algorithm
  PUBLIC aoc_geometry fmt::fmt project_options)
