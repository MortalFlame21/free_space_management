include_directories(${CMAKE_SOURCE_DIR}/include)

Include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1
)
FetchContent_MakeAvailable(Catch2)

add_executable(alloc alloc.cpp)
target_link_libraries(alloc PRIVATE allocator_lib Catch2::Catch2WithMain)

include(CTest)
include(Catch)
catch_discover_tests(alloc)