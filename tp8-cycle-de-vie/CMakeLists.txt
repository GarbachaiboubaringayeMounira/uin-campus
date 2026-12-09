cmake_minimum_required(VERSION 3.25)
project(TP8CycleDeVie VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(TP8_ACTIVER_SANITIZERS "Activer AddressSanitizer et UBSan" OFF)

# Options communes à toutes les cibles
add_library(tp8_options INTERFACE)
target_compile_features(tp8_options INTERFACE cxx_std_23)
target_include_directories(tp8_options INTERFACE ${PROJECT_SOURCE_DIR}/include)

if(MSVC)
    target_compile_options(tp8_options INTERFACE /W4 /permissive- /utf-8)
else()
    target_compile_options(tp8_options INTERFACE
        -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
endif()

if(TP8_ACTIVER_SANITIZERS AND NOT MSVC)
    target_compile_options(tp8_options INTERFACE
        -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(tp8_options INTERFACE
        -fsanitize=address,undefined)
endif()

# Une expérience = un exécutable construit à partir d'une source et de macros.
function(experience nom source)
    add_executable(${nom} app/${source})
    target_link_libraries(${nom} PRIVATE tp8_options)
    if(ARGN)
        target_compile_definitions(${nom} PRIVATE ${ARGN})
    endif()
endfunction()

# Partie A
experience(a1_salle    a1_salle.cpp)
experience(a2_prolonge a2_prolonge.cpp)
experience(a3_fuite    a3_fuite.cpp)
experience(a4_unique   a4_unique.cpp)

# A.2 sans const : ne compile pas, donc exclu de la construction par défaut.
# Pour voir l'erreur : cmake --build --preset debug --target a2_sans_const
experience(a2_sans_const a2_prolonge.cpp SANS_CONST)
set_target_properties(a2_sans_const PROPERTIES EXCLUDE_FROM_ALL TRUE)

# Partie B
experience(b_fragile_echec b_fragile.cpp ECHOUER=true)
experience(b_fragile_ok    b_fragile.cpp ECHOUER=false)

# Partie C
experience(c_variante1 c_vecteur.cpp VARIANTE=1)
experience(c_variante2 c_vecteur.cpp VARIANTE=2)
experience(c_variante3 c_vecteur.cpp VARIANTE=3)
experience(c_variante4 c_vecteur.cpp VARIANTE=4)
