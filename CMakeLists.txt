cmake_minimum_required(VERSION 3.10)

project(minihash CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED true)
set(CMAKE_EXPORT_COMPILE_COMMANDS true)
set(CMAKE_CXX_FLAGS "-g")
set(MH_COMMON_COMPILE_OPTIONS
  -Wall
  -Wextra
  -Wpedantic
  -fstack-usage
  -fsanitize=address
  -fsanitize=undefined
  )

set(MH_COMMON_LINKER_OPTIONS
  -fsanitize=address
  -fsanitize=undefined
  )

add_library(minihash src/lib/minihash64.cpp)
target_include_directories(minihash PUBLIC include)

add_executable(minihash_test test/test.cpp)
target_include_directories(minihash_test PRIVATE include)
target_link_libraries(minihash_test PRIVATE minihash)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  message("++ Using debug compile options.")
  target_compile_options(minihash PUBLIC
    ${MH_COMMON_COMPILE_OPTIONS}
    )

  target_link_options(minihash PUBLIC
    ${MH_COMMON_LINKER_OPTIONS}
    )

  target_compile_options(minihash_test PRIVATE
    ${MH_COMMON_COMPILE_OPTIONS}
    )

  target_link_options(minihash_test PRIVATE
    ${MH_COMMON_LINKER_OPTIONS}
    )
endif()
