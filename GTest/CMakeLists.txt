cmake_minimum_required(VERSION 3.23)
project(tests)

add_executable(tests test-for-lib.cpp)

target_link_libraries(tests PUBLIC

lib

gtest

gtest_main
)