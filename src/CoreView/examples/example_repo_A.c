#define SDL_MAIN_HANDLED
#include "CoreView/components/button.h"
#include "CoreView/components/text_label.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_log.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string.h>
#include <stdio.h>

void exampleA_1() {

    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();

    SDL_Window* window = SDL_CreateWindow("SDL", 640, 480, SDL_WINDOW_RESIZABLE);
    set_screen_to_top_corner(window);

    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);


    SDL_FRect rect = {10, 10, 100, 50};
    SDL_Color bg_color = {200, 200, 200, 255};
    SDL_Color text_color = {0, 0, 0, 255};
    TTF_Font* font = TTF_OpenFont("assets/fonts/Assistant-Regular.ttf", 16);
    const char* text = "button";
    void* on_click = default_button_on_click_toggle_active; 
    
    Button* button = create_button( renderer, rect, text, font, bg_color, text_color, on_click );
    TextLabel* label = create_default_text_label(renderer);

    float corner_radius = 16.0f;

    int running = 1; 
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = 0;
            }
            handle_event_button(button, &event);
        }

        SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);
        SDL_RenderClear(renderer);

        render_button_rounded(renderer, button, corner_radius);

        if (button->is_active) {
            render_text_label(label, renderer);
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    destroy_button(button);
    destroy_text_label(label);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();

    SDL_Quit();
}