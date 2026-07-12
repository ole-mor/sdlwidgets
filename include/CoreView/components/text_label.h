#ifndef TEXT_LABEL_H
#define TEXT_LABEL_H

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdbool.h>

typedef struct TextLabel {
    SDL_FRect rect;
    SDL_Color text_color;
    TTF_Font* font;
    bool owns_font;
    char* text;
    SDL_Texture* text_texture;
} TextLabel;

TextLabel* create_text_label(
    SDL_Renderer* renderer,
    float x,
    float y,
    const char* text,
    TTF_Font* font,
    bool owns_font,
    SDL_Color text_color
);

TextLabel* create_default_text_label(SDL_Renderer* renderer);

void destroy_text_label(TextLabel* label);

void render_text_label(TextLabel* label, SDL_Renderer* renderer);

#endif // TEXT_LABEL_H