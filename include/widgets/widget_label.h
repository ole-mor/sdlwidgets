#ifndef WIDGET_LABEL_H
#define WIDGET_LABEL_H

#include "../core/widget_base.h"
#include <SDL3/SDL_pixels.h>

typedef enum {
    TEXT_ALIGN_LEFT,
    TEXT_ALIGN_CENTER,
    TEXT_ALIGN_RIGHT
} TextAlignment;

typedef struct {
    char* text;
    SDL_Color color;
    TextAlignment alignment;
    SDL_Texture* text_texture;  // Cached rendered text
    int texture_width;
    int texture_height;
    bool needs_update;         // Flag to indicate text needs re-rendering
} LabelData;

// Create a Label widget
Widget* label_create(float x, float y, const char* text, SDL_Color color);

// Text manipulation
void label_set_text(Widget* label, const char* text);
void label_set_color(Widget* label, SDL_Color color);
void label_set_alignment(Widget* label, TextAlignment alignment);

#endif // WIDGET_LABEL_H