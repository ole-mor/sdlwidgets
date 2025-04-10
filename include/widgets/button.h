#ifndef BUTTON_H
#define BUTTON_H

#include <SDL3\SDL.h>
#include <stdbool.h>

typedef void (*ButtonCallback)(void* user_data);

typedef struct {
    SDL_FRect rect;
    SDL_Color color_idle;
    SDL_Color color_hover;
    SDL_Color color_pressed;
    bool is_hovered;
    bool is_pressed;

    ButtonCallback on_click;
    void* user_data;
} Button;

Button button_create(float x, float y, float w, float h, SDL_Color idle_color, ButtonCallback callback, void* user_data);
void button_handle_event(Button* button, const SDL_Event* event, SDL_FPoint mouse_pos);
void button_render(Button* button, SDL_Renderer* renderer);

#endif