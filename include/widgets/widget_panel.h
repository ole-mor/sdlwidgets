#ifndef WIDGET_PANEL_H
#define WIDGET_PANEL_H

#include "../core/widget_base.h"
#include <SDL3/SDL_pixels.h>

// Panel-specific data
typedef struct {
    SDL_Color background_color;
    SDL_Color border_color;
    float border_width;
    bool draw_background;
    bool draw_border;
} PanelStyle;

// Create a panel widget
Widget* panel_create(float x, float y, float w, float h);

// Style configuration
void panel_set_background_color(Widget* panel, SDL_Color color);
void panel_set_border(Widget* panel, SDL_Color color, float width);
void panel_set_layout_strategy(Widget* panel, struct LayoutStrategy* strategy);

#endif // WIDGET_PANEL_H