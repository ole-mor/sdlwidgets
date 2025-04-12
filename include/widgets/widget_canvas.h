#ifndef WIDGET_CANVAS_H
#define WIDGET_CANVAS_H

#include "../core/widget_base.h"
#include <SDL3/SDL_pixels.h>
#include <stdbool.h>

// Custom drawing callback type
typedef void (*CanvasDrawCallback)(Widget* canvas, SDL_Renderer* renderer, void* user_data);

typedef struct {
    SDL_Color background_color;
    SDL_Color border_color;
    float border_width;
    bool clear_on_draw;
    CanvasDrawCallback draw_callback;
    void* callback_data;
    SDL_Texture* canvas_texture;
    bool needs_update;
} CanvasData;

// Create a Canvas widget
Widget* canvas_create(float x, float y, float w, float h);

// Canvas configuration
void canvas_set_background(Widget* canvas, SDL_Color color);
void canvas_set_border(Widget* canvas, SDL_Color color, float width);
void canvas_set_clear_on_draw(Widget* canvas, bool clear);

// Drawing operations
void canvas_set_draw_callback(Widget* canvas, CanvasDrawCallback callback, void* user_data);
void canvas_invalidate(Widget* canvas); // Force redraw
SDL_Texture* canvas_get_texture(Widget* canvas); // Get the underlying texture for direct manipulation

#endif // WIDGET_CANVAS_H