add_library(chess Position.cpp Bitboard.cpp Common.cpp)
target_include_directories(chess PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})