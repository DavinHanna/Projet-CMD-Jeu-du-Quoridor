cmake_minimum_required(VERSION 3.29)
project(projet_quoridor C)

set(CMAKE_C_STANDARD 11)

add_executable(projet_quoridor
    main.c
        menu.c
        jeu.c
        aide.c)
