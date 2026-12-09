cmake_minimum_required(VERSION 3.16)
project(lab_02 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(lab02_lib src/polynomial.cpp)
target_include_directories(lab02_lib PUBLIC src)
target_compile_options(lab02_lib PRIVATE -Wall -Wextra -Wpedantic)

add_executable(lab02_main main.cpp)
target_link_libraries(lab02_main PRIVATE lab02_lib)
target_compile_options(lab02_main PRIVATE -Wall -Wextra -Wpedantic)

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(lab02_tests tests/test_polynomial.cpp)
target_link_libraries(lab02_tests PRIVATE lab02_lib GTest::gtest_main)
target_compile_options(lab02_tests PRIVATE -Wall -Wextra -Wpedantic)

include(GoogleTest)
gtest_discover_tests(lab02_tests)