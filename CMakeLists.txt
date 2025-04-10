# --- Configure SDL Build Options ---
# Keep forcing SDL to build as a static library
set(SDL_SHARED OFF CACHE BOOL "Build SDL as a shared library" FORCE)
set(SDL_STATIC ON CACHE BOOL "Build SDL as a static library" FORCE)

# --- Include SDL3 from Vendored Source ---
add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

# --- Define Your Project ---
set(SOURCES
    src/main.c
    src/core/application.c
    src/core/animation.c
    src/core/math_utils.c
    src/layouts/app_layout.c
    src/layouts/layout.c
    src/widgets/shape.c
    src/widgets/button.c
    src/app/page.c
)

set(INCLUDE_DIRS
    include
)
# Remove WIN32 flag - build as a CONSOLE application
add_executable(sdl_experiment ${SOURCES})
target_include_directories(sdl_experiment PUBLIC ${INCLUDE_DIRS})

# Link against the static SDL3 target
target_link_libraries(sdl_experiment PRIVATE SDL3::SDL3)