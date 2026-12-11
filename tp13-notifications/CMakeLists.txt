cmake_minimum_required(VERSION 3.25)
project(TP13Notifications VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(TP13_ACTIVER_SANITIZERS "Activer AddressSanitizer et UBSan" OFF)

# Options communes à toutes les cibles
add_library(tp13_options INTERFACE)
target_compile_features(tp13_options INTERFACE cxx_std_23)

if(MSVC)
    target_compile_options(tp13_options INTERFACE /W4 /permissive- /utf-8)
else()
    target_compile_options(tp13_options INTERFACE
        -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
endif()

if(TP13_ACTIVER_SANITIZERS AND NOT MSVC)
    target_compile_options(tp13_options INTERFACE
        -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(tp13_options INTERFACE
        -fsanitize=address,undefined)
endif()

# Bibliothèque : la hiérarchie des notificateurs
add_library(notif_core src/notificateur.cpp)
target_include_directories(notif_core PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(notif_core PRIVATE tp13_options)

# Programme de démonstration
add_executable(notifications app/main.cpp)
target_link_libraries(notifications PRIVATE notif_core tp13_options)
