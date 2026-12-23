# Get the year and day name
get_filename_component(AOC_DAY_NAME "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
get_filename_component(AOC_YEAR_DIR "${CMAKE_CURRENT_SOURCE_DIR}" DIRECTORY)
get_filename_component(AOC_YEAR_NAME "${AOC_YEAR_DIR}" NAME)

set(AOC_DAY_DIR "${AOC_REPO_ROOT}/years/${AOC_YEAR_NAME}/${AOC_DAY_NAME}")

foreach(PART_NUMBER IN ITEMS 1 2)
  set(PART_NAME "part${PART_NUMBER}")
  set(AOC_PART_DIR "${AOC_DAY_DIR}/${PART_NAME}")
  if(NOT EXISTS "${AOC_PART_DIR}/solution.cc")
    continue()
  endif()
  if(NOT AOC_PART STREQUAL "ALL" AND NOT AOC_PART STREQUAL "${PART_NUMBER}")
    continue()
  endif()

  set(TARGET_NAME "aoc_${AOC_YEAR_NAME}_${AOC_DAY_NAME}_${PART_NAME}")
  add_library(${TARGET_NAME}_solution STATIC
    "${AOC_PART_DIR}/solution.cc"
    ${DAY_SOURCES})
  target_include_directories(${TARGET_NAME}_solution PUBLIC
    "${AOC_PART_DIR}"
    "${AOC_DAY_DIR}/common"
    "${AOC_REPO_ROOT}"
    "${AOC_REPO_ROOT}/common/geometry"
    "${AOC_REPO_ROOT}/common/algorithm"
    "${AOC_REPO_ROOT}/years/${AOC_YEAR_NAME}")

    # Provide the day-specific input file path to the solution
    target_compile_definitions(${TARGET_NAME}_solution PUBLIC
      "AOC_INPUT_FILE=\"${AOC_REPO_ROOT}/inputs/${AOC_YEAR_NAME}/${AOC_DAY_NAME}.txt\"")


  target_link_libraries(${TARGET_NAME}_solution PUBLIC project_options fmt::fmt)
  target_link_libraries(${TARGET_NAME}_solution PRIVATE ${PART${PART_NUMBER}_LIBRARIES})

  add_executable(${TARGET_NAME} "${AOC_PART_DIR}/main.cc")
  target_link_libraries(${TARGET_NAME} PRIVATE ${TARGET_NAME}_solution)

  set(AOC_PART_TESTS_FILE
    "${AOC_DAY_DIR}/tests/${PART_NAME}_tests.cc")

  # Check if there is unit test files
  if(BUILD_TESTING AND EXISTS "${AOC_PART_TESTS_FILE}")
    include(Catch)
    add_executable(${TARGET_NAME}_tests "${AOC_PART_TESTS_FILE}")
    target_link_libraries(${TARGET_NAME}_tests PRIVATE ${TARGET_NAME}_solution Catch2::Catch2WithMain)
    target_compile_definitions(${TARGET_NAME}_tests PRIVATE
      "AOC_EXAMPLE_FILE=\"${AOC_DAY_DIR}/tests/example/${AOC_DAY_NAME}.txt\"")
    catch_discover_tests(${TARGET_NAME}_tests TEST_PREFIX "${AOC_YEAR_NAME}.${AOC_DAY_NAME}.${PART_NAME}.")
  endif()

endforeach()
