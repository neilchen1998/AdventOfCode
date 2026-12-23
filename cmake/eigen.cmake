if(NOT AOC_PART STREQUAL "1")
  set(PART2_LIBRARIES Eigen3::Eigen)
  if(NOT TARGET Eigen3::Eigen)
    FetchContent_Declare(
      Eigen3
      GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
      GIT_TAG 3.4.0
      GIT_SHALLOW TRUE
      SOURCE_SUBDIR headers-only
      FIND_PACKAGE_ARGS 3.4 CONFIG)
    FetchContent_MakeAvailable(Eigen3)
    if(NOT TARGET Eigen3::Eigen)
      add_library(aoc_eigen INTERFACE)
      target_include_directories(aoc_eigen SYSTEM INTERFACE "${eigen3_SOURCE_DIR}")
      add_library(Eigen3::Eigen ALIAS aoc_eigen)
    endif()
  endif()
endif()
