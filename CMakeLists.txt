cmake_minimum_required(VERSION 3.23)
project(OutputNumbers)

# GoogleTest требует хотя бы C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)

# Для Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_subdirectory(modules-for-test)
add_subdirectory(GTest)

add_executable(MyProgram main.cpp)
target_link_libraries(MyProgram lib)