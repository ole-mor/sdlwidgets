#include "widgets/widget_panel.h"
#include "layouts/layout_strategy.h"
#include <stdlib.h>

static void panel_render(Widget* widget, struct AppContext* context, SDL_Renderer* renderer) {
    PanelStyle* style = (PanelStyle*)widget->user_data;
    if (!style) return;

    // Draw background
    if (style->draw_background) {
        SDL_SetRenderDrawColor(renderer, 
            style->background_color.r,
            style->background_color.g,
            style->background_color.b,
            style->background_color.a);
        // Use float version for rendering
        SDL_RenderFillRectFloat(renderer, &widget->computed_rect);
    }

    // Draw border
    if (style->draw_border && style->border_width > 0) {
        SDL_SetRenderDrawColor(renderer,
            style->border_color.r,
            style->border_color.g,
            style->border_color.b,
            style->border_color.a);
        
        // Use float version for rendering
        SDL_FRect border = {
            widget->computed_rect.x,
            widget->computed_rect.y,
            widget->computed_rect.w,
            style->border_width
        };
        SDL_RenderFillRectFloat(renderer, &border);

        border.y = widget->computed_rect.y + widget->computed_rect.h - style->border_width;
        SDL_RenderFillRectFloat(renderer, &border);

        border = (SDL_FRect){
            widget->computed_rect.x,
            widget->computed_rect.y,
            style->border_width,
            widget->computed_rect.h
        };
        SDL_RenderFillRectFloat(renderer, &border);

        border.x = widget->computed_rect.x + widget->computed_rect.w - style->border_width;
        SDL_RenderFillRectFloat(renderer, &border);
    }
}

static void panel_destroy(Widget* widget) {
    if (!widget) return;
    
    // Free the layout strategy if it exists
    if (widget->layout_node) {
        layout_strategy_destroy(widget->layout_node);
        widget->layout_node = NULL;
    }

    // Free panel style data
    free(widget->user_data);
    widget->user_data = NULL;
}

Widget* panel_create(float x, float y, float w, float h) {
    Widget* panel = widget_create(x, y, w, h);
    if (!panel) return NULL;

    // Initialize panel-specific data
    PanelStyle* style = (PanelStyle*)malloc(sizeof(PanelStyle));
    if (!style) {
        widget_destroy(panel);
        return NULL;
    }

    // Set default style
    style->background_color = (SDL_Color){255, 255, 255, 255};
    style->border_color = (SDL_Color){0, 0, 0, 255};
    style->border_width = 0;
    style->draw_background = true;
    style->draw_border = false;

    panel->user_data = style;
    panel->render = panel_render;
    panel->destroy = panel_destroy;

    return panel;
}

void panel_set_background_color(Widget* panel, SDL_Color color) {
    if (!panel || !panel->user_data) return;
    PanelStyle* style = (PanelStyle*)panel->user_data;
    style->background_color = color;
    style->draw_background = true;
}

void panel_set_border(Widget* panel, SDL_Color color, float width) {
    if (!panel || !panel->user_data) return;
    PanelStyle* style = (PanelStyle*)panel->user_data;
    style->border_color = color;
    style->border_width = width;
    style->draw_border = width > 0;
}

void panel_set_layout_strategy(Widget* panel, struct LayoutStrategy* strategy) {
    if (!panel) return;
    
    // Remove existing strategy if any
    if (panel->layout_node) {
        layout_strategy_destroy(panel->layout_node);
    }
    
    panel->layout_node = strategy;
}