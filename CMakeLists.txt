cmake_minimum_required(VERSION 3.16.3)

project("n-body simulation"
        VERSION 1.0
        LANGUAGES CXX)
        
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
### hier muessen neue Quelldateien (*.cpp) hinzugefuegt werden ###
set(LIBRARY_SOURCES src/nbody/Phase_2.hpp)

# Bibliothek erstellen
set(LIBRARY_NAME n-body)
#add_library(${LIBRARY_NAME} STATIC ${LIBRARY_SOURCES})
add_executable(simulate src/main.cpp)
## ein paar wichtige compiler flags setzen
# C++17 als Standard festlegen
target_compile_features(simulate PUBLIC cxx_std_17)
# include als include-directory festlegen
target_include_directories(simulate PUBLIC include)
# Warnungen aktivieren, basierend auf dem verwendeten C++-compiler
target_compile_options(simulate PUBLIC
        $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
        $<$<CXX_COMPILER_ID:MSVC>:/W4 /WX>
        )
add_compile_options(
        $<$<CONFIG:RELEASE>:-Ofast>
        $<$<CONFIG:RELEASE>:-ffast-math> 
        )


# Bibliothek gegen Executable linken
#target_link_libraries(simulate PRIVATE ${LIBRARY_NAME})
