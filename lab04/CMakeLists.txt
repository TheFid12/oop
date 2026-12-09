cmake_minimum_required(VERSION 3.20)
project(lab_04 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(lab04_lib
    src/celestial_body.cpp
    src/space_objects.cpp
    src/celestial_system.cpp
)
target_include_directories(lab04_lib PUBLIC src)

add_executable(lab04_main main.cpp)
target_link_libraries(lab04_main PRIVATE lab04_lib)

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(lab04_tests tests/test_celestial_system.cpp)
target_link_libraries(lab04_tests PRIVATE lab04_lib GTest::gtest_main)

if(MSVC)
    target_compile_options(lab04_lib PRIVATE /W4)
    target_compile_options(lab04_main PRIVATE /W4)
    target_compile_options(lab04_tests PRIVATE /W4)
else()
    target_compile_options(lab04_lib PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(lab04_main PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(lab04_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(GoogleTest)
gtest_discover_tests(lab04_tests)
