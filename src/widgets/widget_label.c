#include "widgets/widget_label.h"
#include "core/application.h"
#include <stdlib.h>
#include <string.h>
#include <SDL3/SDL.h>

static void update_texture(Widget* widget, struct AppContext* context, SDL_Renderer* renderer) {
    LabelData* data = (LabelData*)widget->user_data;
    if (!data || !data->text) return;

    // Clean up old texture if it exists
    if (data->text_texture) {
        SDL_DestroyTexture(data->text_texture);
        data->text_texture = NULL;
    }

    // For now, render using SDL's basic surface-based text rendering
    // TODO: Add proper font support with SDL_ttf
    SDL_Surface* surface = SDL_CreateSurface(100, 30, SDL_PIXELFORMAT_RGBA32);
    if (!surface) return;

    // Use color mod instead of pixel mapping
    SDL_SetSurfaceColorMod(surface, data->color.r, data->color.g, data->color.b);
    SDL_SetSurfaceAlphaMod(surface, data->color.a);
    SDL_FillSurfaceRect(surface, NULL, 0xFFFFFFFF);

    // Create texture from surface
    data->text_texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (data->text_texture) {
        data->texture_width = surface->w;
        data->texture_height = surface->h;
    }

    SDL_DestroySurface(surface);
    data->needs_update = false;
}

static void label_render(Widget* widget, struct AppContext* context, SDL_Renderer* renderer) {
    LabelData* data = (LabelData*)widget->user_data;
    if (!data) return;

    // Update texture if needed
    if (data->needs_update) {
        update_texture(widget, context, renderer);
    }

    // Render the text texture if available
    if (data->text_texture) {
        SDL_FRect dest = widget->computed_rect;

        // Apply text alignment
        switch (data->alignment) {
            case TEXT_ALIGN_CENTER:
                dest.x += (dest.w - data->texture_width) / 2;
                break;
            case TEXT_ALIGN_RIGHT:
                dest.x += dest.w - data->texture_width;
                break;
            default: // TEXT_ALIGN_LEFT
                break;
        }

        dest.w = (float)data->texture_width;
        dest.h = (float)data->texture_height;

        SDL_RenderTexture(renderer, data->text_texture, NULL, &dest);
    }
}

static void label_destroy(Widget* widget) {
    if (!widget) return;
    
    LabelData* data = (LabelData*)widget->user_data;
    if (data) {
        if (data->text) free(data->text);
        if (data->text_texture) SDL_DestroyTexture(data->text_texture);
        free(data);
    }
}

Widget* label_create(float x, float y, const char* text, SDL_Color color) {
    Widget* label = widget_create(x, y, 100, 30); // Default size, will be adjusted based on text
    if (!label) return NULL;

    LabelData* data = (LabelData*)malloc(sizeof(LabelData));
    if (!data) {
        widget_destroy(label);
        return NULL;
    }

    // Initialize label data
    data->text = text ? strdup(text) : NULL;
    data->color = color;
    data->alignment = TEXT_ALIGN_LEFT;
    data->text_texture = NULL;
    data->texture_width = 0;
    data->texture_height = 0;
    data->needs_update = true;

    label->user_data = data;
    label->render = label_render;
    label->destroy = label_destroy;

    return label;
}

void label_set_text(Widget* label, const char* text) {
    if (!label || !label->user_data) return;
    
    LabelData* data = (LabelData*)label->user_data;
    if (data->text) free(data->text);
    data->text = text ? strdup(text) : NULL;
    data->needs_update = true;
}

void label_set_color(Widget* label, SDL_Color color) {
    if (!label || !label->user_data) return;
    
    LabelData* data = (LabelData*)label->user_data;
    data->color = color;
    data->needs_update = true;
}

void label_set_alignment(Widget* label, TextAlignment alignment) {
    if (!label || !label->user_data) return;
    
    LabelData* data = (LabelData*)label->user_data;
    data->alignment = alignment;
}