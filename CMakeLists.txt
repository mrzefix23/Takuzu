cmake_minimum_required(VERSION 3.0)
project(src C)
include(CTest)
enable_testing()

link_directories(${CMAKE_SOURCE_DIR})

set(CMAKE_C_FLAGS "-std=c99 -Wall")            # options de compilation génériques
set(CMAKE_C_FLAGS_DEBUG "-g -O0 --coverage")   # options de compilation en mode Debug
set(CMAKE_C_FLAGS_RELEASE "-O3")               # options de compilation en mode Release

## find SDL2
include(SDL2.cmake)
message(STATUS "SDL2 include dir: ${SDL2_ALL_INC}")
message(STATUS "SDL2 all libraries: ${SDL2_ALL_LIBS}")
include_directories(${SDL2_ALL_INC})

add_executable(game_text game_text.c)
add_executable(game_solve game_solve.c)
add_executable(game_sdl model.c game_sdl.c)

target_link_libraries(game_sdl ${SDL2_ALL_LIBS} game)
target_link_libraries(game_text game)
target_link_libraries(game_solve game)


add_executable(game_test_ymahdi001 game_test_ymahdi001.c)
add_executable(game_test_lopineaud game_test_lopineaud.c )
add_executable(game_test_nboillot game_test_nboillot.c )

add_library(game game.c game_aux.c game_ext.c game_private.c queue.c game_tools.c)

target_link_libraries(game_test_lopineaud game)
target_link_libraries(game_test_ymahdi001 game)
target_link_libraries(game_test_nboillot game)

#test Loris Pineaud
add_test(test_lopineaud_dummy ./game_test_lopineaud dummy)

add_test(test_lopineaud_game_get_number ./game_test_lopineaud game_get_number)
add_test(test_lopineaud_game_get_next_square ./game_test_lopineaud game_get_next_square)
add_test(test_lopineaud_game_get_next_number ./game_test_lopineaud game_get_next_number)
add_test(test_lopineaud_game_game_is_empty ./game_test_lopineaud game_is_empty)
add_test(test_lopineaud_game_game_is_immutable ./game_test_lopineaud game_is_immutable)
add_test(test_lopineaud_game_has_error ./game_test_lopineaud game_has_error)
add_test(test_lopineaud_game_check_move ./game_test_lopineaud game_check_move)
add_test(test_lopineaud_game_load ./game_test_lopineaud game_load)
add_test(test_lopineaud_game_save ./game_test_lopineaud game_save)

#test Yanis Mahdi
add_test(test_ymahdi001_dummy ./game_test_ymahdi001 dummy)
 
add_test(test_ymahdi001_game_new ./game_test_ymahdi001 game_new)
add_test(test_ymahdi001_game_new_empty ./game_test_ymahdi001 game_new_empty)
add_test(test_ymahdi001_game_copy ./game_test_ymahdi001 game_copy)
add_test(test_ymahdi001_game_equal ./game_test_ymahdi001 game_equal)
add_test(test_ymahdi001_game_delete ./game_test_ymahdi001 game_delete)
add_test(test_ymahdi001_game_set_square ./game_test_ymahdi001 game_set_square)
add_test(test_ymahdi001_game_get_square ./game_test_ymahdi001 game_get_square)
add_test(test_ymahdi001_testv2_game_undo ./game_test_ymahdi001 game_undo)
add_test(test_ymahdi001_testv2_new_ext ./game_test_ymahdi001 game_new_ext)

 

#test Nolan Boillot
add_test(test_nboillot_dummy ./game_test_nboillot dummy)

add_test(test_nboillot_game_play_move ./game_test_nboillot game_play_move)
add_test(test_nboillot_game_is_over ./game_test_nboillot game_is_over)
add_test(test_nboillot_game_restart ./game_test_nboillot game_restart)
add_test(test_nboillot_game_print ./game_test_nboillot game_print)
add_test(test_nboillot_game_default ./game_test_nboillot game_default)
add_test(test_nboillot_game_default_solution ./game_test_nboillot game_default_solution)


# file copy
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/default.txt DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/solution.txt DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

## copy useful data files in build dir
foreach(file "sprites/immu_one.png" "sprites/immu_zero.png" "sprites/zero.png" "sprites/edo.ttf"  "sprites/one.jpg" "sprites/background.jpg" "sprites/empty2.png" "sprites/gameover.png")
  file(COPY ${file} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
endforeach(file)