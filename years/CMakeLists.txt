# Find all subdirectories under 'years'
file(GLOB YEAR_DIRECTORIES CONFIGURE_DEPENDS
     "${CMAKE_CURRENT_SOURCE_DIR}/20[0-9][0-9]")

# Loop through all the subdirectories
foreach(YEAR_DIR IN LISTS YEAR_DIRECTORIES)

  # Get the final component of the path (the name of the year)
  get_filename_component(YEAR_NAME "${YEAR_DIR}" NAME)

  # Check which year should be built based on the given cmake argument
  if(AOC_YEAR STREQUAL "ALL" OR AOC_YEAR STREQUAL YEAR_NAME)

    add_subdirectory("${YEAR_NAME}")

  endif()

endforeach()
