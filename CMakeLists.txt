cmake_minimum_required(VERSION 3.16)
project(parallel_dot_product LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

find_package(OpenMP REQUIRED)

add_library(dot INTERFACE)
target_include_directories(dot INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(dot INTERFACE OpenMP::OpenMP_CXX)

add_executable(main src/main.cpp)
target_link_libraries(main PRIVATE dot)

enable_testing()
add_executable(test_dot tests/test_dot.cpp)
target_link_libraries(test_dot PRIVATE dot)
add_test(NAME dot COMMAND test_dot)

add_executable(test_io tests/test_io.cpp)
target_link_libraries(test_io PRIVATE dot)
add_test(NAME io COMMAND test_io)
set_tests_properties(io PROPERTIES
  WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)