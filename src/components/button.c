#include "components/button.h"
#include "components/text_label.h"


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
    bool owns_font,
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
    button->owns_font = owns_font;
    button->on_click = on_click;
    button->is_hovered = false;
    button->is_pressed = false;
    button->text_texture = NULL;

    button->text = strdup(text);


    SDL_Color white = {255, 255, 255, 255};

    SDL_Surface* text_surface = TTF_RenderText_Blended(button->font, button->text, 0, button->text_color);
    button->text_texture = SDL_CreateTextureFromSurface(renderer, text_surface);

    SDL_DestroySurface(text_surface);

    return button;
}

Button* create_default_button(SDL_Renderer* renderer) {
    Button* button = (Button*)malloc(sizeof(Button));
    button->rect = (SDL_FRect){0, 0, 200, 100};
    button->bg_color = (SDL_Color){200, 200, 200, 200};
    button->text_color = (SDL_Color){0, 0, 0, 200};
    button->is_hovered = false;
    button->is_pressed = false;
    button->is_active = false;
    button->text_texture = NULL;
    button->font = NULL;
    button->text = NULL;
    
    // --- Assign default callback and user_data ---
    button->on_click = default_button_on_click_toggle_active; // Assign the function
    button->user_data = button; // Pass the button itself as user_data for this callback
    // --- End assignment ---

    button->text = strdup("button");
    if (!button->text) { /* Handle error */ return NULL; }

    button->font = TTF_OpenFont("assets/fonts/Assistant-Regular.ttf", 16);
    if (button->font) {
        button->owns_font = true;
   } else {
        button->owns_font = false;
        SDL_Log("Failed to load font: %s", SDL_GetError());
   }

    SDL_Surface* text_surface = TTF_RenderText_Blended(button->font, button->text, 0, button->text_color);
    if (!text_surface) { /* Handle error */ return NULL; }

    button->text_texture = SDL_CreateTextureFromSurface(renderer, text_surface);
    SDL_DestroySurface(text_surface);
    if (!button->text_texture) { /* Handle error */ return NULL; }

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
            if (button->owns_font) {
                TTF_CloseFont(button->font);
            }
            button->font = NULL; // Good practice
       }
        free(button);
    }
}


void default_button_on_click_toggle_active(void* user_data) {
    if (!user_data) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "default_button_on_click_toggle_active called with NULL user_data");
        return;
    }
    // Cast user_data back to the Button pointer
    Button* button = (Button*)user_data;
    // Perform the toggle action
    button->is_active = !button->is_active;
}


void handle_event_button(Button* button, SDL_Event* event) {
    if (!button || !event) return;

    switch (event->type) {
        case SDL_EVENT_MOUSE_MOTION: {
            SDL_FPoint mouse_point = { event->motion.x, event->motion.y };
            button->is_hovered = SDL_PointInRectFloat(&mouse_point, &button->rect);
            if (!button->is_hovered) {
                button->is_pressed = false;
            }
            break;
        }
        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            if ( event->button.button == SDL_BUTTON_LEFT) { 
                SDL_FPoint mouse_point = { (float)event->button.x, (float)event->button.y };
                if (SDL_PointInRectFloat(&mouse_point, &button->rect)) {
                    button->is_pressed = true;
                }
            }
            break;
        }
        case SDL_EVENT_MOUSE_BUTTON_UP: { 
            if (event->button.button == SDL_BUTTON_LEFT && button->is_pressed) {
                button->is_pressed = false;
                SDL_FPoint mouse_point = { (float)event->button.x, (float)event->button.y };
                if (SDL_PointInRectFloat(&mouse_point, &button->rect)) {
                    if (button->on_click) {
                        button->on_click(button->user_data); // Call the function
                    }
                } else if (event->button.button == SDL_BUTTON_LEFT) {
                    button->is_pressed = false;
                }
            }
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

