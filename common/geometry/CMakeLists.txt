file(GLOB GEOMETRY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cc")

add_library(aoc_geometry STATIC ${GEOMETRY_SOURCES})

target_include_directories(aoc_geometry PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

target_link_libraries(aoc_geometry PUBLIC fmt::fmt project_options)
