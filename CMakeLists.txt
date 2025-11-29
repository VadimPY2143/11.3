cmake_minimum_required(VERSION 3.16)
project(10_3)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

enable_testing()

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(10_3 
    main.cpp
        funcs.h
        funcs.cpp
)

add_executable(runTests 
    tests.cpp
        funcs.cpp
)

target_link_libraries(runTests gtest gtest_main)
include(GoogleTest)
gtest_discover_tests(runTests)
