#ifndef TEXT_H
#define TEXT_H

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdbool.h>

typedef struct Text {
    SDL_FRect rect;
    SDL_Color text_color;
    TTF_Font* font;
    bool owns_font;
    char* text;
    SDL_Texture* text_texture;
    
    bool is_editable;
    bool is_focused;
    int cursor_position; // Index into `text`
    bool needs_retexture;
} Text;

Text* create_text(
    SDL_Renderer* renderer,
    float x,
    float y,
    const char* text_str,
    TTF_Font* font,
    bool owns_font,
    SDL_Color text_color,
    bool is_editable
);

Text* create_default_text(SDL_Renderer* renderer, bool is_editable);

void destroy_text(Text* text_comp);

void handle_event_text(Text* text_comp, SDL_Event* event);

void render_text(Text* text_comp, SDL_Renderer* renderer);

#endif // TEXT_H
