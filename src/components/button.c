#include "components/button.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdlib.h>
#include <string.h>

Button* create_button(
    SDL_Renderer* renderer,
    float x,
    float y,
    float w,
    float h,
    const char* text,
    TTF_Font* font,
    SDL_Color bg_color,
    SDL_Color text_color,
    void (*on_click)(void* user_data),
    void* user_data
) {
    Button* button = (Button*)malloc(sizeof(Button));
    button->rect = (SDL_FRect){x, y, w, h};
    button->bg_color = bg_color;
    button->text_color = text_color;
    button->font = font;
    button->on_click = on_click;
    button->user_data = user_data;
    button->is_hovered = false;
    button->is_pressed = false;
    button->text_texture = NULL;

    button->text = strdup(text);


    SDL_Color white = {255, 255, 255, 255};

    SDL_Surface* text_surface = TTF_RenderText_Blended(font, text, 0, text_color);
    SDL_Texture* messageTexture = SDL_CreateTextureFromSurface(renderer, text_surface);
    SDL_FRect messageRect; 

    messageRect.w = (float)text_surface->w;
    messageRect.h = (float)text_surface->h;

    SDL_DestroySurface(text_surface);
/*     messageRect.x = 20.0f;
    messageRect.y = 20.0f; */

    return button;
}

Button* create_default_button(SDL_Renderer* renderer) {
    Button* button = (Button*)malloc(sizeof(Button));
    button->rect = (SDL_FRect){0, 0, 200, 100};
    button->bg_color = (SDL_Color){200, 200, 200, 200};
    button->text_color = (SDL_Color){0, 0, 0, 200};
    button->is_hovered = false;
    button->is_pressed = false;
    button->text_texture = NULL;
    button->font = NULL;
    button->text = NULL;
    
    button->text = "button";
    button->font = TTF_OpenFont("assets/fonts/Assistant-Regular.ttf", 16);

    while (button->font) {
        button->font = TTF_OpenFont("assets/fonts/Assistant-Regular.ttf", 16);
        if (button->font) {
            break;
        }
        SDL_Delay(5);
    }

    SDL_Surface* text_surface = TTF_RenderText_Blended(button->font, button->text, 0, button->text_color);
    SDL_Texture* messageTexture = SDL_CreateTextureFromSurface(renderer, text_surface);
    SDL_FRect messageRect; 

    messageRect.w = (float)text_surface->w;
    messageRect.h = (float)text_surface->h;

    SDL_DestroySurface(text_surface);
/*     messageRect.x = 20.0f;
    messageRect.y = 20.0f; */

    return button;
}


void destroy_button(Button* button) {
    if (button){
        if (button->text_texture) {
            SDL_DestroyTexture(button->text_texture);
            button->text_texture = NULL; // Good practice
        }
        if (button->text){
            free(button->text);
            button->text = NULL; // Good practice
        }        
        if (button->font) {
            TTF_CloseFont(button->font);
            button->font = NULL; // Good practice
       }
        free(button);
    }
}

void handle_event_button(Button* button, SDL_Event* event) {
    if (!button || !event) return;

    switch (event->type) {
        case SDL_EVENT_MOUSE_MOTION: {

            break;
        }
        case SDL_EVENT_MOUSE_BUTTON_DOWN: {

            break;
        }
        case SDL_EVENT_MOUSE_BUTTON_UP: {

            break;
        }
    }
}

void render_button(Button* button, SDL_Renderer* renderer) {
    if (!button || !renderer) return;

    SDL_Color current_bg_color = button->bg_color;

    if (button->is_pressed){
        current_bg_color.r = (Uint8)SDL_max(0, current_bg_color.r - 30);
        current_bg_color.b = (Uint8)SDL_max(0, current_bg_color.b - 30);
        current_bg_color.g = (Uint8)SDL_max(0, current_bg_color.g - 30);
    } else if (button->is_hovered) {
        current_bg_color.r = (Uint8)SDL_max(255, current_bg_color.r + 30);
        current_bg_color.b = (Uint8)SDL_max(255, current_bg_color.b + 30);
        current_bg_color.g = (Uint8)SDL_max(255, current_bg_color.g + 30);
    }

    SDL_SetRenderDrawColor(renderer, current_bg_color.r, current_bg_color.b, current_bg_color.g, current_bg_color.a);
    SDL_RenderFillRect(renderer, &button->rect);

    if (button->text_texture){
        float texW = 0.0f, texH = 0.0f;

        SDL_GetTextureSize(button->text_texture, &texW, &texH); 

        if (texW > 0.0f && texH > 0.0f){
            SDL_FRect text_dest_rect;
            text_dest_rect.w = texW;
            text_dest_rect.h = texH;
            text_dest_rect.x = button->rect.x + (button->rect.w - text_dest_rect.w) / 2.0f;
            text_dest_rect.y = button->rect.y + (button->rect.h - text_dest_rect.h) / 2.0f;

            SDL_RenderTexture(renderer, button->text_texture, NULL, &text_dest_rect);
        }
        
    }

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderRect(renderer, &button->rect);
}