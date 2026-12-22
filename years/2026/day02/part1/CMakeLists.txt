get_filename_component(PART_NAME "${CMAKE_CURRENT_SOURCE_DIR}" NAME)

set(TARGET_NAME "aoc_${AOC_YEAR_NAME}_${AOC_DAY_NAME}_${PART_NAME}")

add_executable(${TARGET_NAME} main.cc solution.cc)

target_link_libraries(${TARGET_NAME} PRIVATE fmt::fmt ${WHEEL_TARGET})
target_link_libraries(${TARGET_NAME} PRIVATE project_options)
