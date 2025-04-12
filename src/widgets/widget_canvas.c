#include "widgets/widget_canvas.h"
#include "core/application.h"
#include <stdlib.h>

static void ensure_texture(Widget* widget, SDL_Renderer* renderer) {
    CanvasData* data = (CanvasData*)widget->user_data;
    if (!data) return;

    if (!data->canvas_texture) {
        data->canvas_texture = SDL_CreateTexture(renderer,
            SDL_PIXELFORMAT_RGBA32,
            SDL_TEXTUREACCESS_TARGET,
            (int)widget->computed_rect.w,
            (int)widget->computed_rect.h);
        data->needs_update = true;
    }
}

static void canvas_render(Widget* widget, struct AppContext* context, SDL_Renderer* renderer) {
    CanvasData* data = (CanvasData*)widget->user_data;
    if (!data) return;

    ensure_texture(widget, renderer);
    if (!data->canvas_texture) return;

    // If needs update, redraw the canvas content
    if (data->needs_update) {
        // Set canvas texture as render target
        SDL_SetRenderTarget(renderer, data->canvas_texture);

        // Clear if requested
        if (data->clear_on_draw) {
            SDL_SetRenderDrawColor(renderer,
                data->background_color.r,
                data->background_color.g,
                data->background_color.b,
                data->background_color.a);
            SDL_RenderClear(renderer);
        }

        // Call custom drawing callback
        if (data->draw_callback) {
            data->draw_callback(widget, renderer, data->callback_data);
        }

        // Reset render target
        SDL_SetRenderTarget(renderer, NULL);
        data->needs_update = false;
    }

    // Draw the canvas texture
    SDL_RenderTexture(renderer, data->canvas_texture, NULL, &widget->computed_rect);

    // Draw border if needed
    if (data->border_width > 0) {
        SDL_SetRenderDrawColor(renderer,
            data->border_color.r,
            data->border_color.g,
            data->border_color.b,
            data->border_color.a);

        // Top border
        SDL_FRect border = {
            widget->computed_rect.x,
            widget->computed_rect.y,
            widget->computed_rect.w,
            data->border_width
        };
        SDL_RenderFillRect(renderer, &border);

        // Bottom border
        border.y = widget->computed_rect.y + widget->computed_rect.h - data->border_width;
        SDL_RenderFillRect(renderer, &border);

        // Left border
        border = (SDL_FRect){
            widget->computed_rect.x,
            widget->computed_rect.y,
            data->border_width,
            widget->computed_rect.h
        };
        SDL_RenderFillRect(renderer, &border);

        // Right border
        border.x = widget->computed_rect.x + widget->computed_rect.w - data->border_width;
        SDL_RenderFillRect(renderer, &border);
    }
}

static bool canvas_handle_event(Widget* widget, struct AppContext* context, const SDL_Event* event) {
    // Canvas only handles events if it has children
    // Custom event handling should be done through callbacks set by the user
    return false;
}

static void canvas_destroy(Widget* widget) {
    if (!widget) return;
    
    CanvasData* data = (CanvasData*)widget->user_data;
    if (data) {
        if (data->canvas_texture) {
            SDL_DestroyTexture(data->canvas_texture);
        }
        free(data);
    }
    widget->user_data = NULL;
}

Widget* canvas_create(float x, float y, float w, float h) {
    Widget* canvas = widget_create(x, y, w, h);
    if (!canvas) return NULL;

    CanvasData* data = (CanvasData*)calloc(1, sizeof(CanvasData));
    if (!data) {
        widget_destroy(canvas);
        return NULL;
    }

    // Initialize data
    data->background_color = (SDL_Color){255, 255, 255, 255};
    data->border_color = (SDL_Color){0, 0, 0, 255};
    data->border_width = 0;
    data->clear_on_draw = true;
    data->draw_callback = NULL;
    data->callback_data = NULL;
    data->canvas_texture = NULL;
    data->needs_update = true;

    canvas->user_data = data;
    canvas->render = canvas_render;
    canvas->handle_event = canvas_handle_event;
    canvas->destroy = canvas_destroy;

    return canvas;
}

void canvas_set_background(Widget* canvas, SDL_Color color) {
    if (!canvas || !canvas->user_data) return;
    
    CanvasData* data = (CanvasData*)canvas->user_data;
    data->background_color = color;
    data->needs_update = true;
}

void canvas_set_border(Widget* canvas, SDL_Color color, float width) {
    if (!canvas || !canvas->user_data) return;
    
    CanvasData* data = (CanvasData*)canvas->user_data;
    data->border_color = color;
    data->border_width = width;
}

void canvas_set_clear_on_draw(Widget* canvas, bool clear) {
    if (!canvas || !canvas->user_data) return;
    
    CanvasData* data = (CanvasData*)canvas->user_data;
    data->clear_on_draw = clear;
}

void canvas_set_draw_callback(Widget* canvas, CanvasDrawCallback callback, void* user_data) {
    if (!canvas || !canvas->user_data) return;
    
    CanvasData* data = (CanvasData*)canvas->user_data;
    data->draw_callback = callback;
    data->callback_data = user_data;
    data->needs_update = true;
}

void canvas_invalidate(Widget* canvas) {
    if (!canvas || !canvas->user_data) return;
    
    CanvasData* data = (CanvasData*)canvas->user_data;
    data->needs_update = true;
}

SDL_Texture* canvas_get_texture(Widget* canvas) {
    if (!canvas || !canvas->user_data) return NULL;
    return ((CanvasData*)canvas->user_data)->canvas_texture;
}