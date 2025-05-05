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
    src/CoreView/components/button.c
    src/CoreView/components/text_label.c
    utils/cJSON/cJSON.c
    utils/cJSON/cJSON_utils.c
    utils/dev/dev_utils.c
    utils/sdl/sdl_utils.c
    src/CoreView/examples/example_repo_A.c
    src/CoreModel/Application/application_metadata.c
    src/CoreModel/Application/application_state.c

)

add_executable(sdl_experiment ${SOURCES})
target_include_directories(sdl_experiment PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(MSVC)
    target_compile_options(sdl_experiment PRIVATE "/FS")
endif()

set(ASSET_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/assets/fonts)
set(ASSET_DESTINATION_DIR ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/assets/fonts)

add_custom_command(
    TARGET sdl_experiment POST_BUILD  # Run this command AFTER sdl_experiment is built
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different # CMake's cross-platform copy command
            "${ASSET_SOURCE_DIR}"    # Source
            "${ASSET_DESTINATION_DIR}" # Destination
    COMMENT "Copying font assets to output directory" # Message shown during build
    VERBATIM # Treat arguments literally
)
# --- End Copy Assets ---

# Link against both SDL3, SDL_ttf and its dependencies
target_link_libraries(sdl_experiment PRIVATE 
    SDL3_ttf::SDL3_ttf
    SDL3::SDL3
)