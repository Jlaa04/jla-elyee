cmake_minimum_required(VERSION 3.29)
project(Game C)

set(CMAKE_C_STANDARD 17)

##########################
# SDL2 paths
##########################

# SDL2
set(SDL2_INCLUDE_DIR "C:/Users/abirj/Downloads/SDL2-devel-2.30.9-mingw/SDL2-2.30.9/x86_64-w64-mingw32/include/SDL2")
set(SDL2_LIB_DIR     "C:/Users/abirj/Downloads/SDL2-devel-2.30.9-mingw/SDL2-2.30.9/x86_64-w64-mingw32/lib")

# SDL2_image
set(SDL2_IMAGE_INCLUDE_DIR "C:/Users/abirj/Downloads/SDL2_image-devel-2.8.2-mingw/SDL2_image-2.8.2/x86_64-w64-mingw32/include/SDL2")
set(SDL2_IMAGE_LIB_DIR     "C:/Users/abirj/Downloads/SDL2_image-devel-2.8.2-mingw/SDL2_image-2.8.2/x86_64-w64-mingw32/lib")

# SDL2_ttf
set(SDL2_TTF_INCLUDE_DIR "C:/Users/abirj/Downloads/SDL2_ttf-devel-2.22.0-mingw/SDL2_ttf-2.22.0/x86_64-w64-mingw32/include/SDL2")
set(SDL2_TTF_LIB_DIR     "C:/Users/abirj/Downloads/SDL2_ttf-devel-2.22.0-mingw/SDL2_ttf-2.22.0/x86_64-w64-mingw32/lib")

# SDL2_mixer
set(SDL2_MIXER_INCLUDE_DIR "C:/Users/abirj/Downloads/SDL2_mixer-devel-2.8.0-mingw/SDL2_mixer-2.8.0/x86_64-w64-mingw32/include/SDL2")
set(SDL2_MIXER_LIB_DIR     "C:/Users/abirj/Downloads/SDL2_mixer-devel-2.8.0-mingw/SDL2_mixer-2.8.0/x86_64-w64-mingw32/lib")

##########################
# Include and link dirs
##########################

include_directories(
        ${SDL2_INCLUDE_DIR}
        ${SDL2_IMAGE_INCLUDE_DIR}
        ${SDL2_TTF_INCLUDE_DIR}
        ${SDL2_MIXER_INCLUDE_DIR}
)

link_directories(
        ${SDL2_LIB_DIR}
        ${SDL2_IMAGE_LIB_DIR}
        ${SDL2_TTF_LIB_DIR}
        ${SDL2_MIXER_LIB_DIR}
)

##########################
# Build
##########################

add_executable(Game
        src/main.c
        src/game.c
        src/player.c
        src/ball.c
        src/menu.h
        src/menu.c
        src/states.h
        src/states.c
        src/timer.c
        src/score.c
        src/score.h
        src/timer.h
        src/instructions.c
        src/gameover.c
        src/instructions.h
)

##########################
# Link libraries
##########################

target_link_libraries(Game
        mingw32
        SDL2main
        SDL2
        SDL2_image
        SDL2_ttf
        SDL2_mixer
        -mwindows
)
