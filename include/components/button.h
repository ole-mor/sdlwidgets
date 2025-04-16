#ifndef BUTTON_H
#define BUTTON_H

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

typedef struct Button Button;

typedef void (*ButtonOnClickCallback)(void* user_data);

struct Button {
    SDL_FRect rect;
    SDL_Color bg_color;
    SDL_Color text_color;
    char* text;
    TTF_Font* font;
    bool owns_font;
    SDL_Texture* text_texture;
    ButtonOnClickCallback on_click; // Use the defined function pointer type
    void* user_data;              // Will hold the pointer to the Button itself

    bool is_hovered;
    bool is_pressed;
    bool is_active;
};

Button* create_button(
    SDL_Renderer* renderer,
    float x,
    float y,
    float w,
    float h,
    const char* text,
    TTF_Font* font,
    bool owns_font,
    SDL_Color bg_color,
    SDL_Color text_color,
    void *on_click
);

Button* create_default_button(SDL_Renderer* renderer);

void destroy_button(Button* button);

void handle_event_button(Button* button, SDL_Event* event);

void render_button(Button* button, SDL_Renderer* renderer);

void default_button_on_click_toggle_active(void* user_data);

void render_button_rounded(SDL_Renderer* renderer, Button* button, float radius);


#endif