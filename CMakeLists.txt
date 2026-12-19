cmake_minimum_required(VERSION 3.25)
project(CIS277_Assignment7 CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -pedantic)
include_directories(${CMAKE_SOURCE_DIR})

add_executable(directory_demo main.cpp CampusSort.cpp)
add_executable(student_tests tests/student_tests.cpp CampusSort.cpp)
add_executable(public_tests tests/public_tests.cpp CampusSort.cpp)
