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


#test game.h
add_test(game_new)
add_test(game_new_empty)
add_test(game_copy)
add_test(game_equal)
add_test(game_delete)
add_test(game_set_square)
add_test(game_get_square)
add_test(game_get_number)
add_test(game_get_next_square)
add_test(game_get_next_number)
add_test(game_is_empty)
add_test(game_is_immutable)
add_test(game_has_error)
add_test(game_check_move)
add_test(game_play_move)
add_test(game_is_over)
add_test(game_restart)


#test game_aux.h
add_test(game_print)
add_test(game_default)
add_test(game_default_solution)