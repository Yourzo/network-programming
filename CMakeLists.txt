cmake_minimum_required(VERSION 4.3)
project(buttler)

set(CMAKE_CXX_STANDARD 20)
add_subdirectory(logger)

add_executable(buttler main.cpp)
target_link_libraries(buttler PRIVATE logger)
target_compile_options(buttler PRIVATE "-Wall" "-Wextra" "-Wpedantic" "-O3")