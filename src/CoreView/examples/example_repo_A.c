#define SDL_MAIN_HANDLED
#include "CoreView/components/button.h"
#include "CoreView/components/text_label.h"
#include "CoreView/components/image.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_log.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string.h>
#include <stdio.h>

#include "dev/dev_utils.h"
#include "sdl/sdl_utils.h"

// Data structure to pass to our fluid-resize callback
typedef struct {
    SDL_Renderer* renderer;
    Button* button;
    TextLabel* label;
    Image* logo;
    float corner_radius;
} AppData;

// Clean rendering function that can be called from both the main loop AND the resize callback
void do_render(AppData* data) {
    SDL_SetRenderDrawColor(data->renderer, 128, 128, 128, 255);
    SDL_RenderClear(data->renderer);

    render_button_rounded(data->renderer, data->button, data->corner_radius);

    if (data->button->is_active) {
        render_text_label(data->label, data->renderer);
        render_image(data->logo, data->renderer);
    }

    SDL_RenderPresent(data->renderer);
}

// The "Watcher" callback that macOS triggers during live-resize
bool SDLCALL resize_watcher(void* userdata, SDL_Event* event) {
    if (event->type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
        AppData* data = (AppData*)userdata;
        int new_pw = event->window.data1;
        int new_ph = event->window.data2;
        
        // Update logical size immediately
        SDL_SetRenderLogicalPresentation(data->renderer, new_pw, new_ph, SDL_LOGICAL_PRESENTATION_STRETCH);
        
        // Force a redraw while the user is dragging
        do_render(data);
    }
    return true;
}

void exampleA_1() {
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();

    SDL_Window* window = SDL_CreateWindow("SDL", 0, 0, SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY | SDL_WINDOW_MAXIMIZED);
    set_screen_to_top_corner(window);
    SDL_SetAppIcon(window, "assets/images/sdlw_logo.png");

    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
    
    int pw, ph, lw, lh;
    SDL_GetWindowSize(window, &lw, &lh);
    SDL_GetWindowSizeInPixels(window, &pw, &ph);
    float scale = (float)pw / (float)lw;
    
    SDL_SetRenderLogicalPresentation(renderer, pw, ph, SDL_LOGICAL_PRESENTATION_STRETCH);
    SDL_SetRenderScale(renderer, scale, scale);

    TTF_Font* font = TTF_OpenFont("assets/fonts/Assistant-Regular.ttf", 28);
    SDL_FRect rect = {0, 0, 64, 32};
    SDL_Color bg_color = {200, 200, 200, 255};
    SDL_Color text_color = {0, 0, 0, 255};
    
    AppData data;
    data.renderer = renderer;
    data.button = create_button(renderer, rect, "button", font, bg_color, text_color, default_button_on_click_toggle_active, NULL);
    data.label = create_default_text_label(renderer);
    data.logo = create_image(renderer, (SDL_FRect){0, 70, 48, 48}, "assets/images/sdlw.png", NULL);
    data.corner_radius = 12.0f;

    // Register the watcher for fluid real-time scaling
    SDL_AddEventWatch(resize_watcher, &data);

    int running = 1; 
    SDL_Event event;

    // Initial render so the screen isn't blank before the first event
    do_render(&data);

    while (running) {
        // SDL_WaitEvent puts the thread to sleep (0% CPU) until an event occurs
        if (SDL_WaitEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = 0;
            }
            handle_event_button(data.button, &event);
            
            // Process any other pending events in the queue
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT) {
                    running = 0;
                }
                handle_event_button(data.button, &event);
            }

            // Only redraw the screen when an event has occurred
            do_render(&data);
        }
    }

    // Cleanup
    SDL_RemoveEventWatch(resize_watcher, &data);
    destroy_button(data.button);
    destroy_text_label(data.label);
    destroy_image(data.logo);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();
}
