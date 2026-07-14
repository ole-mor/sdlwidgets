#include "CoreView/components/text.h"
#include <SDL3/SDL_log.h>
#include <stdlib.h>
#include <string.h>


Text* create_text(
    SDL_Renderer* renderer,
    float x,
    float y,
    const char* text_str,
    TTF_Font* font,
    bool owns_font,
    SDL_Color text_color,
    bool is_editable
) {
    Text* text_comp = (Text*)malloc(sizeof(Text));

    text_comp->rect = (SDL_FRect){x, y, 0, 0};
    text_comp->text_color = text_color;
    text_comp->font = font;
    text_comp->owns_font = owns_font;
    text_comp->text_texture = NULL;
    text_comp->text = NULL;
    text_comp->is_editable = is_editable;
    text_comp->is_focused = false;
    text_comp->cursor_position = 0;
    text_comp->needs_retexture = false;

    text_comp->text = strdup(text_str);
    if (text_comp->text) {
        text_comp->cursor_position = strlen(text_comp->text);
    }

    SDL_Surface* text_surface = TTF_RenderText_Blended(text_comp->font, text_comp->text, 0, text_comp->text_color);
    if (text_surface) {
        text_comp->rect.w = (float)text_surface->w;
        text_comp->rect.h = (float)text_surface->h;
        text_comp->text_texture = SDL_CreateTextureFromSurface(renderer, text_surface);
        SDL_DestroySurface(text_surface);
    }

    return text_comp;
}


Text* create_default_text(SDL_Renderer* renderer, bool is_editable) {
    Text* text_comp = (Text*)malloc(sizeof(Text));

    text_comp->rect = (SDL_FRect){0, 32, 200, 100};
    text_comp->text_color = (SDL_Color){0, 0, 0, 255};
    text_comp->font = NULL;
    text_comp->owns_font = false;
    text_comp->text_texture = NULL;
    text_comp->text = NULL;
    text_comp->is_editable = is_editable;
    text_comp->is_focused = false;
    text_comp->cursor_position = 0;
    text_comp->needs_retexture = false;

    const char* default_text = "Default Text";
    text_comp->text = strdup(default_text);
    if (text_comp->text) {
        text_comp->cursor_position = strlen(text_comp->text);
    }

    const char* font_path = "assets/fonts/Assistant-Regular.ttf";
    int font_size = 28;
    text_comp->font = TTF_OpenFont(font_path, font_size);
    if (text_comp->font) {
        text_comp->owns_font = true;
    } else {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "create_default_text: Failed to load font '%s': %s", font_path, SDL_GetError());
        free(text_comp->text);
        free(text_comp);
        return NULL;
    }

    SDL_Surface* text_surface = TTF_RenderText_Blended(text_comp->font, text_comp->text, 0, text_comp->text_color);
    if (text_surface) {
        text_comp->rect.w = (float)text_surface->w;
        text_comp->rect.h = (float)text_surface->h;
        text_comp->text_texture = SDL_CreateTextureFromSurface(renderer, text_surface);
        SDL_DestroySurface(text_surface);
    }

    return text_comp;
}


void destroy_text(Text* text_comp) {
    if (!text_comp) {
        return;
    }

    if (text_comp->text_texture) {
        SDL_DestroyTexture(text_comp->text_texture);
        text_comp->text_texture = NULL;
    }

    if (text_comp->text) {
        free(text_comp->text);
        text_comp->text = NULL;
    }

    if (text_comp->font) {
        if (text_comp->owns_font) {
            TTF_CloseFont(text_comp->font);
        }
        text_comp->font = NULL;
    }

    free(text_comp);
}

void handle_event_text(Text* text_comp, SDL_Event* event) {
    if (!text_comp || !text_comp->is_editable) return;

    switch (event->type) {
        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            if (event->button.button == SDL_BUTTON_LEFT) {
                SDL_FPoint mouse_point = { (float)event->button.x, (float)event->button.y };
                if (SDL_PointInRectFloat(&mouse_point, &text_comp->rect)) {
                    if (!text_comp->is_focused) {
                        text_comp->is_focused = true;
                        SDL_StartTextInput(SDL_GetWindowFromEvent(event));
                    }
                } else {
                    if (text_comp->is_focused) {
                        text_comp->is_focused = false;
                        SDL_StopTextInput(SDL_GetWindowFromEvent(event));
                    }
                }
            }
            break;
        }
        case SDL_EVENT_TEXT_INPUT: {
            if (text_comp->is_focused && event->text.text) {
                size_t insert_len = strlen(event->text.text);
                size_t old_len = text_comp->text ? strlen(text_comp->text) : 0;
                char* new_text = (char*)malloc(old_len + insert_len + 1);
                
                if (text_comp->text) {
                    strncpy(new_text, text_comp->text, text_comp->cursor_position);
                }
                strcpy(new_text + text_comp->cursor_position, event->text.text);
                if (text_comp->text) {
                    strcpy(new_text + text_comp->cursor_position + insert_len, text_comp->text + text_comp->cursor_position);
                    free(text_comp->text);
                }
                text_comp->text = new_text;
                text_comp->cursor_position += insert_len;
                text_comp->needs_retexture = true;
            }
            break;
        }
        case SDL_EVENT_KEY_DOWN: {
            if (text_comp->is_focused) {
                if (event->key.key == SDLK_BACKSPACE && text_comp->cursor_position > 0) {
                    // Simple ASCII backspace for now
                    size_t len = strlen(text_comp->text);
                    for (int i = text_comp->cursor_position - 1; i < len; i++) {
                        text_comp->text[i] = text_comp->text[i + 1];
                    }
                    text_comp->cursor_position--;
                    text_comp->needs_retexture = true;
                } else if (event->key.key == SDLK_LEFT && text_comp->cursor_position > 0) {
                    text_comp->cursor_position--;
                } else if (event->key.key == SDLK_RIGHT && text_comp->cursor_position < (text_comp->text ? (int)strlen(text_comp->text) : 0)) {
                    text_comp->cursor_position++;
                }
            }
            break;
        }
    }
}


void render_text(Text* text_comp, SDL_Renderer* renderer) {
    if (!text_comp || !renderer) {
        return;
    }

    if (text_comp->needs_retexture) {
        if (text_comp->text_texture) {
            SDL_DestroyTexture(text_comp->text_texture);
            text_comp->text_texture = NULL;
        }
        if (text_comp->text && strlen(text_comp->text) > 0) {
            SDL_Surface* text_surface = TTF_RenderText_Blended(text_comp->font, text_comp->text, 0, text_comp->text_color);
            if (text_surface) {
                text_comp->rect.w = (float)text_surface->w;
                text_comp->rect.h = (float)text_surface->h;
                text_comp->text_texture = SDL_CreateTextureFromSurface(renderer, text_surface);
                SDL_DestroySurface(text_surface);
            }
        } else {
            text_comp->rect.w = 0;
            text_comp->rect.h = TTF_GetFontHeight(text_comp->font);
        }
        text_comp->needs_retexture = false;
    }

    if (text_comp->text_texture) {
        float scaleX = 1.0f, scaleY = 1.0f;
        SDL_GetRenderScale(renderer, &scaleX, &scaleY);

        SDL_FRect draw_rect = text_comp->rect;
        float texW, texH;
        SDL_GetTextureSize(text_comp->text_texture, &texW, &texH);
        
        draw_rect.w = texW / scaleX;
        draw_rect.h = texH / scaleY;

        SDL_RenderTexture(renderer, text_comp->text_texture, NULL, &draw_rect);
    }
    
    if (text_comp->is_focused) {
        // Draw cursor
        float cursor_x = text_comp->rect.x;
        if (text_comp->text && text_comp->cursor_position > 0) {
            int w = 0, h = 0;
            // TTF_GetStringSize with length parameter avoids modifying the string
            TTF_GetStringSize(text_comp->font, text_comp->text, text_comp->cursor_position, &w, &h);
            
            float scaleX = 1.0f;
            float scaleY = 1.0f;
            SDL_GetRenderScale(renderer, &scaleX, &scaleY);
            cursor_x += (w / scaleX);
        }
        
        // Blink cursor based on time
        if ((SDL_GetTicks() / 500) % 2 == 0) {
            float cursor_h = TTF_GetFontHeight(text_comp->font);
            float scaleY = 1.0f;
            float scaleX = 1.0f;
            SDL_GetRenderScale(renderer, &scaleX, &scaleY);
            SDL_SetRenderDrawColor(renderer, text_comp->text_color.r, text_comp->text_color.g, text_comp->text_color.b, text_comp->text_color.a);
            SDL_RenderLine(renderer, cursor_x, text_comp->rect.y, cursor_x, text_comp->rect.y + (cursor_h / scaleY));
        }
    }
}
