#ifndef BUTTON_H
#define BUTTON_H

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

typedef struct Button Button;

struct Button {
    SDL_FRect rect;
    SDL_Color bg_color;
    SDL_Color text_color;
    char* text;
    TTF_Font* font;
    SDL_Texture* text_texture;
    void (*on_click)(void* user_data);
    void* user_data;
    bool is_hovered;
    bool is_pressed;
};

Button* create_button(
    SDL_Renderer* renderer,
    float x,
    float y,
    float w,
    float h,
    const char* text,
    TTF_Font* font,
    SDL_Color bg_color,
    SDL_Color text_color,
    void (*on_click)(void* user_data),
    void* user_data
);

Button* create_default_button(SDL_Renderer* renderer);

void destroy_button(Button* button);

void handle_event_button(Button* button, SDL_Event* event);

void render_button(Button* button, SDL_Renderer* renderer);

#endif