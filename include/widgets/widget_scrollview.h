#ifndef WIDGET_SCROLLVIEW_H
#define WIDGET_SCROLLVIEW_H

#include "../core/widget_base.h"
#include <SDL3/SDL_pixels.h>

typedef struct {
    float scroll_x;
    float scroll_y;
    float content_width;
    float content_height;
    bool show_horizontal;
    bool show_vertical;
    SDL_Color scrollbar_color;
    SDL_Color scrollbar_hover_color;
    float scrollbar_width;
    bool is_scrolling_h;
    bool is_scrolling_v;
} ScrollViewData;

// Create a ScrollView widget
Widget* scrollview_create(float x, float y, float w, float h);

// ScrollView configuration
void scrollview_set_content_size(Widget* scrollview, float width, float height);
void scrollview_set_scroll_position(Widget* scrollview, float x, float y);
void scrollview_set_scrollbar_color(Widget* scrollview, SDL_Color color, SDL_Color hover_color);
void scrollview_set_scrollbar_width(Widget* scrollview, float width);

// Scroll helpers
void scrollview_scroll_to(Widget* scrollview, float x, float y);
void scrollview_scroll_by(Widget* scrollview, float delta_x, float delta_y);

#endif // WIDGET_SCROLLVIEW_H