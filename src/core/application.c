#include "core/application.h"
#include "layouts/layout.h"
#include "app/page.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_log.h>
#include <stdio.h>

int get_primary_screen_size(int* width, int* height) {
    SDL_DisplayID displayID = SDL_GetPrimaryDisplay();
    if (displayID == 0) { // Error check: SDL_GetPrimaryDisplay returns 0 on error
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Could not get primary display ID: %s", SDL_GetError());
        return -1; // Indicate error
    }

    // Get the current display mode
    const SDL_DisplayMode *displayMode = SDL_GetCurrentDisplayMode(displayID);
    // Or: const SDL_DisplayMode *displayMode = SDL_GetDesktopDisplayMode(displayID);

    if (!displayMode) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Could not get display mode for display %u: %s", displayID, SDL_GetError());
        return -1; // Indicate error
    }

    // Extract width and height
    if (width) *width = displayMode->w;
    if (height) *height = displayMode->h;

    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Primary display (%u) size: %d x %d", displayID, displayMode->w, displayMode->h);
    return 0; // Indicate success
}

bool initialize_app(AppContext* context, const char* title, int width, int height) {
    if (!context) return false;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL could not initialize! SDL_Error: %s", SDL_GetError());
        return false;
    }

    // Initialize font system
    if (!font_system_init()) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Font system could not initialize!");
        SDL_Quit();
        return false;
    }
    
    // Load default font
    if (!font_manager_load_font("assets/fonts/OpenSans-Regular.ttf", "default")) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Could not load default font!");
        font_system_cleanup();
        SDL_Quit();
        return false;
    }

    context->window = SDL_CreateWindow(title, width, height, SDL_WINDOW_RESIZABLE);
    if (!context->window) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Window could not be created! SDL_Error: %s", SDL_GetError());
        SDL_Quit();
        return false;
    }

    int screen_width, screen_height;
    if (get_primary_screen_size(&screen_width, &screen_height) == 0) {
        SDL_Log("Screenwidth: %d, Screenheight: %d", screen_width, screen_height);
    }

    int desired_x_of_rendered_window = screen_width - width - 1; // Window has 1 in padding
    int desired_y_of_rendered_window = 38; // Window "nav on windows has h="

    SDL_SetWindowPosition(context->window, desired_x_of_rendered_window, desired_y_of_rendered_window);

    context->renderer = SDL_CreateRenderer(context->window, NULL);
    if (!context->renderer) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Renderer could not be created! SDL_Error: %s", SDL_GetError());
        SDL_DestroyWindow(context->window);
        SDL_Quit();
        return false;
    }

    context->perf_frequency = SDL_GetPerformanceFrequency();
    context->last_frame_time = SDL_GetPerformanceCounter();
    context->is_running = true;
    context->mouse_pos.x = 0.0f;
    context->mouse_pos.y = 0.0f;
    context->root_layout = NULL;
    context->current_page = NULL;

    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Application initialized successfully.");
    return true;
}

float calculate_delta_time(AppContext* context) {
    if (!context || context->perf_frequency == 0) {
        return 0.0f;
    }
    Uint64 now = SDL_GetPerformanceCounter();
    Uint64 elapsed_ticks = now - context->last_frame_time;
    context->last_frame_time = now;
    float delta_seconds = (float)elapsed_ticks / (float)context->perf_frequency;
    // Clamp delta time to avoid large jumps if debugging or paused
    if (delta_seconds > 0.1f) {
         delta_seconds = 0.1f;
    }
    return delta_seconds;
}

void run_main_loop(AppContext* context) {
    if (!context) return;
    context->is_running = true;

    while (context->is_running) {
        float delta_time_sec = calculate_delta_time(context);
        handle_events(context);
        update_app(context, delta_time_sec);
        render_app(context);
    }
}

void handle_events(AppContext* context) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            context->is_running = false;
        }
        if (event.type == SDL_EVENT_MOUSE_MOTION) {
             context->mouse_pos.x = event.motion.x;
             context->mouse_pos.y = event.motion.y;
        }
        if (event.type == SDL_EVENT_WINDOW_RESIZED) {
            int width, height;
            SDL_GetWindowSize(context->window, &width, &height);
            SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Window resized to %d x %d", width, height);
            SDL_FRect new_bounds = { 0.0f, 0.0f, (float)width, (float)height };
            if (context->root_layout) {
                layout_node_update_tree(context->root_layout, new_bounds);
            }
        }

        // Dispatch event using the dispatcher system
        dispatcher_handle_sdl_event(context, &event);
    }
}

void update_app(AppContext* context, float delta_time_sec) {
    if (context->current_page) {
        page_update(context->current_page, delta_time_sec);
    }
}

void render_app(AppContext* context) {
    if (!context || !context->renderer) return;
    SDL_SetRenderDrawColor(context->renderer, 12, 12, 12, 255);
    SDL_RenderClear(context->renderer);

    if (context->current_page) {
        page_render(context->current_page, context);
    }

    SDL_RenderPresent(context->renderer);
}

void cleanup_app(AppContext* context) {
    if (!context) return;

    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Starting cleanup...");

    if (context->current_page) {
       page_destroy(context->current_page);
       context->current_page = NULL;
       SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Page destroyed.");
    }
    if (context->root_layout) {
        layout_node_destroy_tree(context->root_layout);
        context->root_layout = NULL;
        SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Layout tree destroyed.");
    }

    if (context->renderer) {
        SDL_DestroyRenderer(context->renderer);
        context->renderer = NULL;
        SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Renderer destroyed.");
    }
    if (context->window) {
        SDL_DestroyWindow(context->window);
        context->window = NULL;
        SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Window destroyed.");
    }

    // Clean up font system
    font_system_cleanup();
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Font system cleaned up.");

    SDL_Quit();
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "SDL quit. Application cleaned up.");
}