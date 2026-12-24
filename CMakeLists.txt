cmake_minimum_required(VERSION 4.4)
project(ParticleBoxSimSWO C)

add_compile_options(-fcommon)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_C_STANDARD 99)

include_directories(src)

set(SDL_XINPUT OFF CACHE BOOL "" FORCE)

# to find SDL2 library on computer
include(FetchContent) 
FetchContent_Declare( 
        SDL2 GIT_REPOSITORY https://github.com/libsdl-org/SDL.git 
        GIT_TAG release-2.30.10 )

FetchContent_MakeAvailable(SDL2)
include_directories(${SDL2_INCLUDE_DIRS})

add_executable(PBoxSWO 
        src/main.c 
        src/physics.h 
        src/renderer.h 
        src/physics.c 
        src/renderer.c)

# link SDL2 to project executable
target_link_libraries(PBoxSWO PRIVATE SDL2::SDL2main SDL2::SDL2-static)
