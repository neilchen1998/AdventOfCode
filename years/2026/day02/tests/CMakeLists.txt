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

include(Catch)

# The example file path
set(EXAMPLE_FILE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/example/${AOC_DAY_NAME}.txt")

cmake_path(GET CMAKE_CURRENT_SOURCE_DIR PARENT_PATH DAY_DIR)

foreach(PART_NUMBER IN ITEMS 1 2)
  if(NOT AOC_PART STREQUAL "ALL" AND NOT AOC_PART STREQUAL "${PART_NUMBER}")
    continue()
  endif()

  set(PART_NAME "part${PART_NUMBER}")
  set(PART_DIR "${DAY_DIR}/${PART_NAME}")
  set(TARGET_NAME "aoc_${AOC_YEAR_NAME}_${AOC_DAY_NAME}_${PART_NAME}_tests")

  add_executable(${TARGET_NAME} "${PART_NAME}_tests.cpp"
                 "${PART_DIR}/solution.cc")

  target_include_directories(${TARGET_NAME} PRIVATE "${PART_DIR}")

  target_compile_definitions(
    ${TARGET_NAME}
    PRIVATE "AOC_EXAMPLE_FILE=\"${EXAMPLE_FILE_PATH}\"")

  target_link_libraries(${TARGET_NAME} PRIVATE Catch2::Catch2WithMain fmt::fmt)
  target_link_libraries(${TARGET_NAME} PRIVATE project_options)

  catch_discover_tests(${TARGET_NAME} TEST_PREFIX
                       "${AOC_YEAR_NAME}.${AOC_DAY_NAME}.${PART_NAME}.")
endforeach()
