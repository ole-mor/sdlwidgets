cmake_minimum_required(VERSION 3.30)
project(SDLExperiment)

if(COMMAND cmake_policy)
    cmake_policy(SET CMP0003 NEW)
endif()

# set(SDL_SHARED OFF CACHE BOOL "Build SDL as a shared library" FORCE)
# set(SDL_STATIC ON CACHE BOOL "Build SDL as a static library" FORCE)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

set(SDLTTF_VENDORED ON)

add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)
add_subdirectory(vendored/SDL_ttf EXCLUDE_FROM_ALL)

# --- Define Your Project ---
set(SOURCES
    src/main.c
)

# set(INCLUDE_DIRS
#     include
#     vendored/SDL/include
#     vendored/SDL_ttf/include
# )

# Remove WIN32 flag - build as a CONSOLE application
add_executable(sdl_experiment ${SOURCES})
# target_include_directories(sdl_experiment PUBLIC ${INCLUDE_DIRS})

# Link against both SDL3, SDL_ttf and its dependencies
target_link_libraries(sdl_experiment PRIVATE 
    SDL3_ttf::SDL3_ttf
    SDL3::SDL3
)