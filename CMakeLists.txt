cmake_minimum_required(VERSION 3.30)
project(SDLExperiment)

if(COMMAND cmake_policy)
    cmake_policy(SET CMP0003 NEW)
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

# Enable compile_commands.json for editor linting
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

# --- Include SDL3 using FetchContent ---
FetchContent_Declare(
  SDL3
  GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
  GIT_TAG release-3.2.6
  OVERRIDE_FIND_PACKAGE
)

# --- Include SDL_ttf using FetchContent ---
FetchContent_Declare(
  SDL3_ttf
  GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
  GIT_TAG main 
)

FetchContent_Declare(
  SDL3_image
  GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
  GIT_TAG release-3.2.0
)

set(SDLTTF_VENDORED ON)
set(SDLTTF_SAMPLES OFF CACHE BOOL "" FORCE)
set(SDL3_TESTS OFF CACHE BOOL "" FORCE)

# Use shared libraries for maximum compatibility with FetchContent
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_SHARED ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(SDL3)

# Help SDL3_ttf find the fetched SDL3
set(SDL3_DIR "${sdl3_BINARY_DIR}" CACHE PATH "" FORCE)
list(APPEND CMAKE_PREFIX_PATH "${sdl3_BINARY_DIR}")

FetchContent_MakeAvailable(SDL3_ttf)

# Help SDL3_image find the fetched SDL3 and disable bloat
set(SDL3IMAGE_AVIF OFF CACHE BOOL "" FORCE)
set(SDL3IMAGE_JXL OFF CACHE BOOL "" FORCE)
set(SDL3IMAGE_WEBP OFF CACHE BOOL "" FORCE)
set(SDL3IMAGE_TIF OFF CACHE BOOL "" FORCE)
set(SDL3IMAGE_SAMPLES OFF CACHE BOOL "" FORCE)
set(SDL3IMAGE_TESTS OFF CACHE BOOL "" FORCE)

set(SDL3_DIR "${sdl3_BINARY_DIR}" CACHE PATH "" FORCE)
list(APPEND CMAKE_PREFIX_PATH "${sdl3_BINARY_DIR}")

FetchContent_MakeAvailable(SDL3_image)

# --- Define Your Project ---
set(SOURCES
    src/main.c
    src/CoreView/components/button.c
    src/CoreView/components/checkbox.c
    src/CoreView/components/text.c
    src/CoreView/components/image.c
    utils/cJSON/cJSON.c
    utils/cJSON/cJSON_utils.c
    utils/dev/dev_utils.c
    utils/sdl/sdl_utils.c
    src/CoreView/examples/example_repo_A.c
    src/CoreView/layouts/models/boxmodel.c
    src/CoreView/layouts/flex.c
    src/CoreView/layouts/grid.c
    src/CoreView/node.c
    src/CoreModel/Application/application_metadata.c
    src/CoreModel/Application/application_state.c
)

add_executable(sdl_experiment ${SOURCES})
target_include_directories(sdl_experiment PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/utils
)

if(MSVC)
    target_compile_options(sdl_experiment PRIVATE "/FS")
endif()

# Move assets
set(FONT_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/assets/fonts)
set(FONT_DESTINATION_DIR ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/assets/fonts)
set(IMAGE_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/assets/images)
set(IMAGE_DESTINATION_DIR ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/assets/images)

add_custom_command(
    TARGET sdl_experiment POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
            "${FONT_SOURCE_DIR}"
            "${FONT_DESTINATION_DIR}"
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
            "${IMAGE_SOURCE_DIR}"
            "${IMAGE_DESTINATION_DIR}"
    COMMENT "Copying assets to output directory"
    VERBATIM
)

# Link against both SDL3, SDL_ttf and its dependencies
find_library(COREGRAPHICS_FRAMEWORK CoreGraphics)
target_link_libraries(sdl_experiment PRIVATE 
    SDL3_ttf::SDL3_ttf-shared
    SDL3_image::SDL3_image-shared
    SDL3::SDL3-shared
    ${COREGRAPHICS_FRAMEWORK}
)