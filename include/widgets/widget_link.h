#ifndef WIDGET_LINK_H
#define WIDGET_LINK_H

#include "../core/widget_base.h"
#include "../core/callbacks.h"
#include <SDL3/SDL_pixels.h>
#include <stdbool.h>

typedef void (*LinkClickCallback)(Widget* link, const char* target, void* user_data);

typedef struct {
    char* text;
    char* target;          // Navigation target identifier
    SDL_Color text_color;
    SDL_Color hover_color;
    SDL_Color active_color;
    bool is_hovered;
    bool is_pressed;
    SDL_Texture* text_texture;
    bool needs_update;
    LinkClickCallback click_callback;
    void* callback_data;
} LinkData;

// Create a Link widget
Widget* link_create(float x, float y, float w, float h, const char* text, const char* target);

// Link configuration
void link_set_text(Widget* link, const char* text);
void link_set_target(Widget* link, const char* target);
void link_set_colors(Widget* link, SDL_Color text, SDL_Color hover, SDL_Color active);
void link_set_click_callback(Widget* link, LinkClickCallback callback, void* user_data);

#endif // WIDGET_LINK_H