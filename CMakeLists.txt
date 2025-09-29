cmake_minimum_required(VERSION 3.26)
project(Chess)

enable_testing()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")

set(CMAKE_CXX_STANDARD 20)

add_subdirectory(src)

add_executable(kek main.cpp)
target_link_libraries(kek PRIVATE chess)

add_subdirectory(tests)