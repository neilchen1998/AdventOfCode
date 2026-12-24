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

# Find all subdirectories under 'years'
file(GLOB YEAR_DIRECTORIES CONFIGURE_DEPENDS
     "${CMAKE_CURRENT_SOURCE_DIR}/20[0-9][0-9]")

# Loop through all the subdirectories
foreach(YEAR_DIR IN LISTS YEAR_DIRECTORIES)

  # Get the final component of the path (the name of the year)
  get_filename_component(YEAR_NAME "${YEAR_DIR}" NAME)

  # Check which year should be built based on the given cmake argument
  if(AOC_YEAR STREQUAL "ALL" OR AOC_YEAR STREQUAL YEAR_NAME)

    add_subdirectory("${YEAR_DIR}")

  endif()

endforeach()
