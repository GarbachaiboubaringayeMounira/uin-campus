cmake_minimum_required(VERSION 3.25)
project(TP7CarteCampus VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(TP7_ACTIVER_SANITIZERS "Activer AddressSanitizer et UBSan" OFF)

# Options communes à toutes les cibles
add_library(tp7_options INTERFACE)
target_compile_features(tp7_options INTERFACE cxx_std_23)

if(MSVC)
    target_compile_options(tp7_options INTERFACE /W4 /permissive- /utf-8)
else()
    target_compile_options(tp7_options INTERFACE
        -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
endif()

if(TP7_ACTIVER_SANITIZERS AND NOT MSVC)
    target_compile_options(tp7_options INTERFACE
        -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(tp7_options INTERFACE
        -fsanitize=address,undefined)
endif()

# Bibliothèque : la classe CarteCampus
add_library(carte_core src/carte_campus.cpp)
target_include_directories(carte_core PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(carte_core PRIVATE tp7_options)

# Programme de démonstration
add_executable(carte app/main.cpp)
target_link_libraries(carte PRIVATE carte_core tp7_options)
