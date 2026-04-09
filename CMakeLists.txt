cmake_minimum_required(VERSION 3.15...4.0.0)

project(memory_allocation LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)

include_directories(${CMAKE_SOURCE_DIR}/include)

add_library(allocator_lib src/allocator.cpp)
target_include_directories(allocator_lib PUBLIC ${CMAKE_SOURCE_DIR}/include)

add_executable(mem_allocation src/main.cpp src/runner.cpp)
target_link_libraries(mem_allocation PRIVATE allocator_lib)

enable_testing()
add_subdirectory(test)