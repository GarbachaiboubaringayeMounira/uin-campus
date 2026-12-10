cmake_minimum_required(VERSION 3.25)
project(TP12EtudiantMoniteur VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(TP12_ACTIVER_SANITIZERS "Activer AddressSanitizer et UBSan" OFF)

# Options communes à toutes les cibles
add_library(tp12_options INTERFACE)
target_compile_features(tp12_options INTERFACE cxx_std_23)

if(MSVC)
    target_compile_options(tp12_options INTERFACE /W4 /permissive- /utf-8)
else()
    target_compile_options(tp12_options INTERFACE
        -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
endif()

if(TP12_ACTIVER_SANITIZERS AND NOT MSVC)
    target_compile_options(tp12_options INTERFACE
        -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(tp12_options INTERFACE
        -fsanitize=address,undefined)
endif()

# Une expérience = un exécutable construit à partir d'une source et de macros.
function(experience nom source)
    add_executable(${nom} app/${source})
    target_link_libraries(${nom} PRIVATE tp12_options)
    if(ARGN)
        target_compile_definitions(${nom} PRIVATE ${ARGN})
    endif()
endfunction()

# Partie A
experience(a1_losange   losange.cpp)
experience(a4_virtuel   losange.cpp HERITAGE_VIRTUEL CORRIGE)

# A.2 et A.3 ne compilent pas (c'est le but) : exclus de la construction par défaut.
#   cmake --build --preset debug --target a2_nom_ambigu
#   cmake --build --preset debug --target a3_virtuel_sans_correction
experience(a2_nom_ambigu losange.cpp AFFICHER_NOM)
experience(a3_virtuel_sans_correction losange.cpp HERITAGE_VIRTUEL)
set_target_properties(a2_nom_ambigu a3_virtuel_sans_correction PROPERTIES EXCLUDE_FROM_ALL TRUE)

# Partie B
experience(b_composition composition.cpp)
