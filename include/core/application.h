#ifndef FRAMEWORK_CORE_APPLICATION_H
#define FRAMEWORK_CORE_APPLICATION_H

#include <SDL3/SDL.h>
#include <stdbool.h>

typedef struct LayoutNode LayoutNode; // Forward declare
typedef struct Page Page;             // Forward declare

typedef struct AppContext {
    SDL_Window* window;
    SDL_Renderer* renderer;
    Uint64 perf_frequency;
    Uint64 last_frame_time;
    bool is_running;
    SDL_FPoint mouse_pos;

    LayoutNode* root_layout;    // Root of the layout tree
    Page* current_page;         // Pointer to the active page/content manager

} AppContext;

bool initialize_app(AppContext* context, const char* title, int width, int height);
void cleanup_app(AppContext* context);
void run_main_loop(AppContext* context);

float calculate_delta_time(AppContext* context);
void handle_events(AppContext* context);
void update_app(AppContext* context, float delta_time_sec);
void render_app(AppContext* context);

#endif // FRAMEWORK_CORE_APPLICATION_H