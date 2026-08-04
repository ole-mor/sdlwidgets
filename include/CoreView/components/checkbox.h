#ifndef CHECKBOX_H
#define CHECKBOX_H

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

typedef struct Checkbox Checkbox;

typedef void (*CheckboxOnClickCallback)(void* user_data);

struct Checkbox {
    SDL_FRect rect;
    SDL_Color bg_color;
    SDL_Color symbol_color;
    SDL_Color outline_color;
    SDL_Color focus_color;

    CheckboxOnClickCallback on_click;
    void* user_data;

    bool is_pressed;
    bool is_checked;
    bool is_hovered;
};

Checkbox* create_checkbox(
    SDL_Renderer* renderer,
    SDL_FRect rect,
    SDL_Color bg_color,
    SDL_Color symbol_color,
    SDL_Color outline_color,
    SDL_Color focus_color,
    void (*on_click)(void* user_data),
    void* user_data
);

Checkbox* create_default_checkbox(SDL_Renderer* renderer);

void destroy_checkbox(Checkbox* checkbox);

void handle_event_checkbox(Checkbox* checkbox, SDL_Event* event);

void render_checkbox(SDL_Renderer* renderer, Checkbox* checkbox);

void default_checkbox_on_click_toggle_checked(void* user_data);

void render_checkbox_rounded(SDL_Renderer* renderer, Checkbox* checkbox, float radius);


#endif
