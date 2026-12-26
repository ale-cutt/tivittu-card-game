cmake_minimum_required(VERSION 4.1)
project(Tivittu C)

set(CMAKE_C_STANDARD 11)

include(FetchContent)

# Configura il download di Raylib direttamente da GitHub
FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG        master # puoi anche specificare una versione precisa, es. 5.0
)

# Scarica e rende disponibile Raylib
FetchContent_MakeAvailable(raylib)

add_executable(Tivittu main.c
        decks.c
        decks.h
        render.c
        render.h
        game_state.c
        game_state.h
        raygui.h
        player.c
        player.h)

# Collega Raylib al tuo eseguibile
target_link_libraries(Tivittu PRIVATE raylib)