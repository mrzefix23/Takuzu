cmake_minimum_required(VERSION 2.6)
project(src C)
enable_testing()

include(CTest)
enable_testing()

set(CMAKE_VERBOSE_MAKEFILE OFF)
set(CMAKE_C_FLAGS "-std=c99 -g -Wall") 

add_executable(game_text game_text.c game.h game_aux.h game_ext.h queue.h game)
add_library(game game.c game_aux.c game_ext.c queue.c game_struct.h)
target_link_libraries(game_text game m)

#test Loris Pineaud
add_test(test_lopineaud_dummy ./game_test_lopineaud dummy)
add_executable(game_test_lopineaud game_test_lopineaud.c game.h game_aux.h)
target_link_libraries(game_test_lopineaud game m)

add_test(test_lopineaud_game_get_number ./game_test_lopineaud game_get_number)
add_test(test_lopineaud_game_get_next_square ./game_test_lopineaud game_get_next_square)
add_test(test_lopineaud_game_get_next_number ./game_test_lopineaud game_get_next_number)
add_test(test_lopineaud_game_game_is_empty ./game_test_lopineaud game_is_empty)
add_test(test_lopineaud_game_game_is_immutable ./game_test_lopineaud game_is_immutable)
add_test(test_lopineaud_game_has_error ./game_test_lopineaud game_has_error)
add_test(test_lopineaud_game_check_move ./game_test_lopineaud game_check_move)

#test Yanis Mahdi
add_test(test_ymahdi001_dummy ./game_test_ymahdi001 dummy)
add_executable(game_test_ymahdi001 game_test_ymahdi001.c)
target_link_libraries(game_test_ymahdi001 game m)
 
add_test(test_ymahdi001_game_new ./game_test_ymahdi001 game_new)
add_test(test_ymahdi001_game_new_empty ./game_test_ymahdi001 game_new_empty)
add_test(test_ymahdi001_game_copy ./game_test_ymahdi001 game_copy)
add_test(test_ymahdi001_game_equal ./game_test_ymahdi001 game_equal)
add_test(test_ymahdi001_game_delete ./game_test_ymahdi001 game_delete)
add_test(test_ymahdi001_game_set_square ./game_test_ymahdi001 game_set_square)
add_test(test_ymahdi001_game_get_square ./game_test_ymahdi001 game_get_square)
add_test(test_ymahdi001_game_undo ./game_test_ymahdi001 game_undo)
 

#test Nolan Boillot
add_test(test_nboillot_dummy ./game_test_nboillot dummy)
add_executable(game_test_nboillot game_test_nboillot.c game.h game_aux.h)
target_link_libraries(game_test_nboillot game m)

add_test(test_nboillot_game_play_move ./game_test_nboillot game_play_move)
add_test(test_nboillot_game_is_over ./game_test_nboillot game_is_over)
add_test(test_nboillot_game_restart ./game_test_nboillot game_restart)
add_test(test_nboillot_game_print ./game_test_nboillot game_print)
add_test(test_nboillot_game_default ./game_test_nboillot game_default)
add_test(test_nboillot_game_default_solution ./game_test_nboillot game_default_solution)
