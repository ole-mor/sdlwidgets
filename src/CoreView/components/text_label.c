#include "CoreView/components/text_label.h"
#include <SDL3/SDL_log.h>
#include <stdlib.h>
#include <string.h>


TextLabel* create_text_label(
    SDL_Renderer* renderer,
    float x,
    float y,
    const char* text,
    TTF_Font* font,
    bool owns_font,
    SDL_Color text_color
) {

    TextLabel* label = (TextLabel*)malloc(sizeof(TextLabel));

    label->rect = (SDL_FRect){x, y, 0, 0};
    label->text_color = text_color;
    label->font = font;
    label->owns_font = owns_font;
    label->text_texture = NULL;
    label->text = NULL;

    label->text = strdup(text);

    SDL_Surface* text_surface = TTF_RenderText_Blended(label->font, label->text, 0, label->text_color);

    label->rect.w = (float)text_surface->w;
    label->rect.h = (float)text_surface->h;

    label->text_texture = SDL_CreateTextureFromSurface(renderer, text_surface);
    SDL_DestroySurface(text_surface);

    return label;
}


TextLabel* create_default_text_label(SDL_Renderer* renderer) {
    TextLabel* label = (TextLabel*)malloc(sizeof(TextLabel));

    label->rect = (SDL_FRect){0, 32, 200, 100};
    label->text_color = (SDL_Color){0, 0, 0, 255};
    label->font = NULL;
    label->owns_font = false;
    label->text_texture = NULL;
    label->text = NULL;

    const char* default_text = "Default Text";
    label->text = strdup(default_text);

    const char* font_path = "assets/fonts/Assistant-Regular.ttf";
    int font_size = 28;
    label->font = TTF_OpenFont(font_path, font_size);
    if (label->font) {
        label->owns_font = true;
    } else {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "create_default_text_label: Failed to load font '%s': %s", font_path, SDL_GetError());
        free(label->text);
        free(label);
        return NULL;
    }

    SDL_Surface* text_surface = TTF_RenderText_Blended(label->font, label->text, 0, label->text_color);

    label->rect.w = (float)text_surface->w;
    label->rect.h = (float)text_surface->h;

    label->text_texture = SDL_CreateTextureFromSurface(renderer, text_surface);
    SDL_DestroySurface(text_surface);

    return label;
}


void destroy_text_label(TextLabel* label) {
    if (!label) {
        return;
    }

    if (label->text_texture) {
        SDL_DestroyTexture(label->text_texture);
        label->text_texture = NULL;
    }

    if (label->text) {
        free(label->text);
        label->text = NULL;
    }

    if (label->font) {
        if (label->owns_font) {
            TTF_CloseFont(label->font);
        }
        label->font = NULL;
    }

    free(label);
}


void render_text_label(TextLabel* label, SDL_Renderer* renderer) {
    if (!label || !renderer || !label->text_texture) {
        return;
    }

    float scaleX = 1.0f, scaleY = 1.0f;
    SDL_GetRenderScale(renderer, &scaleX, &scaleY);

    SDL_FRect draw_rect = label->rect;
    float texW, texH;
    SDL_GetTextureSize(label->text_texture, &texW, &texH);
    
    draw_rect.w = texW / scaleX;
    draw_rect.h = texH / scaleY;

    SDL_RenderTexture(renderer, label->text_texture, NULL, &draw_rect);
}
