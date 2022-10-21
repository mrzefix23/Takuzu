cmake_minimum_required(VERSION 2.6)
project(src C)
enable_testing()

include(CTest)
enable_testing()

set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_C_FLAGS "-std=c99 -g -Wall")
link_directories(${CMAKE_SOURCE_DIR})

add_executable(game_text game_text.c game.h game_aux.h)
target_link_libraries(game_text game m)


#test Loris Pineaud
add_test(test_lopineaud_dummy ./game_test_lopineaud dummy)
add_executable(game_test_lopineaud game_test_lopineaud.c)
#test Yanis Mahdi
add_test(test_ymahdi001_dummy ./game_test_ymahdi001 dummy)
add_executable(game_test_ymahdi001 game_test_ymahdi001.c)

#test Nolan Boillot