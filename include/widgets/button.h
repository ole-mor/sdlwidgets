#ifndef WIDGET_BUTTON_H
#define WIDGET_BUTTON_H

#include "core/widget_base.h"
#include <SDL3/SDL_pixels.h>
#include <stdbool.h>

// Forward declarations
typedef struct Widget Widget;
typedef void (*ButtonClickCallback)(Widget* button, void* user_data);

typedef struct ButtonData {
    char* label;
    bool enabled;
    bool is_hovered;
    bool is_pressed;
    SDL_Color text_color;
    SDL_Color background_color;
    SDL_Color border_color;
    float border_width;
    SDL_Texture* text_texture;
    float text_width;
    float text_height;
    bool needs_update;
    ButtonClickCallback click_callback;
    void* callback_data;
} ButtonData;

// Function declarations
Widget* button_create(float x, float y, float w, float h, const char* label);
void button_set_label(Widget* button, const char* label);
void button_set_enabled(Widget* button, bool enabled);
void button_set_colors(Widget* button, SDL_Color text, SDL_Color bg, SDL_Color border);
void button_set_border_width(Widget* button, float width);
void button_set_click_callback(Widget* button, ButtonClickCallback callback, void* user_data);

#endif // WIDGET_BUTTON_H