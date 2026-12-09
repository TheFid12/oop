cmake_minimum_required(VERSION 3.20)
project(lab_03 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(lab03_lib
    src/grade.cpp
    src/gradeset.cpp
)
target_include_directories(lab03_lib PUBLIC src)

add_executable(lab03_main main.cpp)
target_link_libraries(lab03_main PRIVATE lab03_lib)

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(lab03_tests tests/test_grade_set.cpp)
target_link_libraries(lab03_tests PRIVATE lab03_lib GTest::gtest_main)

if(MSVC)
    target_compile_options(lab03_lib PRIVATE /W4)
    target_compile_options(lab03_main PRIVATE /W4)
    target_compile_options(lab03_tests PRIVATE /W4)
else()
    target_compile_options(lab03_lib PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(lab03_main PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(lab03_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(GoogleTest)
gtest_discover_tests(lab03_tests)
