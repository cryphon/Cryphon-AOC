cmake_minimum_required(VERSION 3.25)
project(aoc LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   # for clangd

option(AOC_SANITIZE "Build with ASan + UBSan" ON)

add_library(aoc_common INTERFACE)
target_include_directories(aoc_common INTERFACE ${CMAKE_SOURCE_DIR}/common)
target_compile_options(aoc_common INTERFACE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
target_compile_definitions(aoc_common INTERFACE AOC_ROOT="${CMAKE_SOURCE_DIR}")
if(AOC_SANITIZE)
  target_compile_options(aoc_common INTERFACE -fsanitize=address,undefined -fno-omit-frame-pointer)
  target_link_options(aoc_common INTERFACE -fsanitize=address,undefined)
endif()

enable_testing()

# Every folder matching YYYY/dayDD becomes an executable named yYYYY_dDD.
file(GLOB day_dirs LIST_DIRECTORIES true CONFIGURE_DEPENDS
     "${CMAKE_SOURCE_DIR}/[0-9][0-9][0-9][0-9]/day[0-9][0-9]")

foreach(dir IN LISTS day_dirs)
  cmake_path(GET dir FILENAME day_name)          # day01
  cmake_path(GET dir PARENT_PATH year_dir)
  cmake_path(GET year_dir FILENAME year)         # 2025
  string(SUBSTRING "${day_name}" 3 2 day)        # 01
  set(target "y${year}_d${day}")

  add_executable(${target} ${dir}/main.cpp)
  target_link_libraries(${target} PRIVATE aoc_common)
  target_compile_definitions(${target} PRIVATE AOC_YEAR=${year} AOC_DAY="${day}")

  # Example tests: exampleN.txt + exampleN.expected (line 1 = part 1, line 2 = part 2,
  # "?" or a missing line = not checked yet).
  file(GLOB examples CONFIGURE_DEPENDS "${dir}/example*.txt")
  foreach(ex IN LISTS examples)
    cmake_path(GET ex STEM ex_name)
    set(expected_file "${dir}/${ex_name}.expected")
    if(NOT EXISTS "${expected_file}")
      continue()
    endif()
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${expected_file}")
    file(STRINGS "${expected_file}" answers)
    list(LENGTH answers n)
    foreach(part RANGE 1 2)
      math(EXPR idx "${part} - 1")
      if(idx LESS n)
        list(GET answers ${idx} want)
        string(STRIP "${want}" want)
        if(NOT want STREQUAL "" AND NOT want STREQUAL "?")
          set(test "${target}_${ex_name}_p${part}")
          add_test(NAME ${test} COMMAND ${target} ${ex})
          set_tests_properties(${test} PROPERTIES
            PASS_REGULAR_EXPRESSION "Part ${part}: ${want}( |\n|$)"
            LABELS "y${year};${target}")
        endif()
      endif()
    endforeach()
  endforeach()
endforeach()
