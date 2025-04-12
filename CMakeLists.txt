cmake_minimum_required(VERSION 3.16)
project(sdl_experiment C)

# --- Configure Build Options ---
set(SDL_SHARED OFF CACHE BOOL "Build SDL as a shared library" FORCE)
set(SDL_STATIC ON CACHE BOOL "Build SDL as a static library" FORCE)
set(BUILD_SHARED_LIBS OFF)

# Configure SDL_ttf options
set(SDL3TTF_VENDORED ON CACHE BOOL "Use vendored SDL3_ttf" FORCE)
set(SDL3TTF_INSTALL OFF CACHE BOOL "Don't install SDL3_ttf" FORCE)
set(SDL3TTF_SAMPLES OFF CACHE BOOL "Don't build SDL3_ttf samples" FORCE)

# --- Include vendored dependencies ---
add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)
add_subdirectory(vendored/SDL_ttf EXCLUDE_FROM_ALL)

# --- Define Project Sources ---
set(SOURCES
    src/main.c
    src/core/application.c
    src/core/animation.c
    src/core/math_utils.c
    src/core/font_manager.c
    src/core/dispatcher.c
    src/core/widget_base.c
    src/core/event.c
    src/core/callbacks.c
    src/layouts/app_layout.c
    src/layouts/layout.c
    src/layouts/layout_box.c
    src/layouts/layout_strategy.c
    src/widgets/shape.c
    src/widgets/button.c
    src/widgets/widget_canvas.c
    src/widgets/widget_label.c
    src/widgets/widget_link.c
    src/widgets/widget_panel.c
    src/widgets/widget_scrollview.c
    src/widgets/widget_textarea.c
    src/widgets/widget_textinput.c
    src/app/page.c
)

set(INCLUDE_DIRS
    include
    vendored/SDL/include
    vendored/SDL_ttf/include
)

# Build executable
add_executable(sdl_experiment ${SOURCES})
target_include_directories(sdl_experiment PUBLIC ${INCLUDE_DIRS})

# Link libraries
target_link_libraries(sdl_experiment PRIVATE 
    SDL3::SDL3-static  # Use imported target if available
    SDL3_ttf
    freetype           # Added freetype dependency for SDL_ttf
)

# Add necessary system libraries for Windows static builds if SDL3::SDL3-static doesn't cover them
if(WIN32)
    target_link_libraries(sdl_experiment PRIVATE kernel32 user32 gdi32 winspool shell32 ole32 oleaut32 uuid comdlg32 advapi32 imm32 version)
endif()