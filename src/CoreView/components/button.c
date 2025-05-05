#include "CoreView/components/button.h"
#include "CoreView/components/text_label.h"


#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define RRC_TOP_LEFT     0
#define RRC_TOP_RIGHT    1
#define RRC_BOTTOM_LEFT  2
#define RRC_BOTTOM_RIGHT 3


Button* create_button(
    SDL_Renderer* renderer,
    SDL_FRect rect,
    const char* text,
    TTF_Font* font,
    SDL_Color bg_color,
    SDL_Color text_color,
    void (*on_click)(void* user_data),
    void* user_data
) {

    /* Usage:
         
    SDL_FRect rect = {10, 10, 100, 50};
    SDL_Color bg_color = {200, 200, 200, 255};
    SDL_Color text_color = {0, 0, 0, 255};
    TTF_Font* font = TTF_OpenFont("assets/fonts/Assistant-Regular.ttf", 16);
    const char* text = "button";
    void* on_click = default_button_on_click_toggle_active; // Assign the function
    
    Button* button = create_button( renderer, rect, text, font, bg_color, text_color, on_click );
    
    */

    Button* button = (Button*)malloc(sizeof(Button));
    button->rect = rect;
    button->bg_color = bg_color;
    button->text_color = text_color;
    button->font = NULL;
    button->on_click = on_click;
    button->is_hovered = false;
    button->is_pressed = false;
    button->text_texture = NULL;

    button->user_data = button;

    button->text = strdup(text);
    if (!button->text) { /**/ return NULL; }

    button->font = font;
    if (button->font) {
        button->owns_font = true;
   } else {
        button->owns_font = false;
        SDL_Log("Failed to load font: %s", SDL_GetError());
   }


    SDL_Surface* text_surface = TTF_RenderText_Blended(button->font, button->text, 0, button->text_color);
    if (!text_surface) { /**/ return NULL; }

    button->text_texture = SDL_CreateTextureFromSurface(renderer, text_surface);
    SDL_DestroySurface(text_surface);
    if (!button->text_texture) { /**/ return NULL; }

    return button;
}

Button* create_default_button(SDL_Renderer* renderer) {
    /* Usage:
         
    Button* button = create_default_button(renderer);
    
    */


    Button* button = (Button*)malloc(sizeof(Button));
    button->rect = (SDL_FRect){10, 10, 100, 50};
    button->bg_color = (SDL_Color){200, 200, 200, 255};
    button->text_color = (SDL_Color){0, 0, 0, 255};
    button->is_hovered = false;
    button->is_pressed = false;
    button->is_active = false;
    button->text_texture = NULL;
    button->font = NULL;
    button->text = NULL;

    button->on_click = default_button_on_click_toggle_active;
    button->user_data = button;

    button->text = strdup("button");
    if (!button->text) { /**/ return NULL; }

    button->font = TTF_OpenFont("assets/fonts/Assistant-Regular.ttf", 16);
    if (button->font) {
        button->owns_font = true;
   } else {
        button->owns_font = false;
        SDL_Log("Failed to load font: %s", SDL_GetError());
   }

    SDL_Surface* text_surface = TTF_RenderText_Blended(button->font, button->text, 0, button->text_color);
    if (!text_surface) { /**/ return NULL; }

    button->text_texture = SDL_CreateTextureFromSurface(renderer, text_surface);
    SDL_DestroySurface(text_surface);
    if (!button->text_texture) { /**/ return NULL; }

    return button;
}


void destroy_button(Button* button) {
    if (button){
        if (button->text_texture) {
            SDL_DestroyTexture(button->text_texture);
            button->text_texture = NULL;
        }
        if (button->text){
            free(button->text);
            button->text = NULL;
        }        
        if (button->font) {
            if (button->owns_font) {
                TTF_CloseFont(button->font);
            }
            button->font = NULL;
       }
        free(button);
    }
}


void default_button_on_click_toggle_active(void* user_data) {
    if (!user_data) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "default_button_on_click_toggle_active called with NULL user_data");
        return;
    }
    Button* button = (Button*)user_data;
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
                        button->on_click(button->user_data);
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



static void draw_filled_quarter_circle(SDL_Renderer* renderer, float center_x, float center_y, float radius, int quadrant) {
    if (radius < 1.0f) return;

    int r_int = (int)SDL_roundf(radius);
    int r_sq = r_int * r_int;

    for (int y_offset = 0; y_offset <= r_int; ++y_offset) {
        int x_offset = (int)SDL_roundf(SDL_sqrtf((float)(r_sq - y_offset * y_offset)));
        float line_y, start_x, end_x;

        switch (quadrant) {
            case RRC_TOP_LEFT:
                line_y = center_y - y_offset;
                start_x = center_x - x_offset;
                end_x = center_x;
                break;
            case RRC_TOP_RIGHT:
                line_y = center_y - y_offset;
                start_x = center_x;
                end_x = center_x + x_offset;
                break;
            case RRC_BOTTOM_LEFT:
                line_y = center_y + y_offset;
                start_x = center_x - x_offset;
                end_x = center_x;
                break;
            case RRC_BOTTOM_RIGHT:
                line_y = center_y + y_offset;
                start_x = center_x;
                end_x = center_x + x_offset;
                break;
            default: return;
        }

        SDL_FRect scan_line = { start_x, line_y, end_x - start_x, 1.0f };
        if (scan_line.w < 0) scan_line.w = 0;
        SDL_RenderFillRect(renderer, &scan_line);
    }
}


void render_button_rounded(SDL_Renderer* renderer, Button* button, float radius) {
    if (!button || !renderer) return;

    SDL_Color current_bg_color = button->bg_color;

    if (button->is_pressed) {
        current_bg_color.r = (Uint8)SDL_max(0, button->bg_color.r - 40);
        current_bg_color.g = (Uint8)SDL_max(0, button->bg_color.g - 40);
        current_bg_color.b = (Uint8)SDL_max(0, button->bg_color.b - 40);
    } else if (button->is_hovered) {
        current_bg_color.r = (Uint8)SDL_min(255, button->bg_color.r + 30);
        current_bg_color.g = (Uint8)SDL_min(255, button->bg_color.g + 30);
        current_bg_color.b = (Uint8)SDL_min(255, button->bg_color.b + 30);
    }

    float max_radius_w = button->rect.w / 2.0f;
    float max_radius_h = button->rect.h / 2.0f;
    float r = SDL_min(radius, SDL_min(max_radius_w, max_radius_h));

    float x = button->rect.x;
    float y = button->rect.y;
    float w = button->rect.w;
    float h = button->rect.h;

    if (r < 1.0f) {
        SDL_SetRenderDrawColor(renderer, current_bg_color.r, current_bg_color.g, current_bg_color.b, current_bg_color.a);
        SDL_RenderFillRect(renderer, &button->rect);
        if (button->text_texture){
            float texW = 0.0f, texH = 0.0f;
            SDL_GetTextureSize(button->text_texture, &texW, &texH);
            if (texW > 0.0f && texH > 0.0f){
                SDL_FRect text_dest_rect;
                text_dest_rect.w = texW; text_dest_rect.h = texH;
                text_dest_rect.x = x + (w - texW) / 2.0f;
                text_dest_rect.y = y + (h - texH) / 2.0f;
                SDL_RenderTexture(renderer, button->text_texture, NULL, &text_dest_rect);
            }
        }
        return;
    }

    SDL_SetRenderDrawColor(renderer, current_bg_color.r, current_bg_color.g, current_bg_color.b, current_bg_color.a);
    SDL_FRect v_rect = {x, y + r, w, h - 2 * r};
    SDL_RenderFillRect(renderer, &v_rect);

    SDL_FRect h_rect = {x + r, y, w - 2 * r, h};
    SDL_RenderFillRect(renderer, &h_rect);

    draw_filled_quarter_circle(renderer, x + r,     y + r,     r, RRC_TOP_LEFT);
    draw_filled_quarter_circle(renderer, x + w - r, y + r,     r, RRC_TOP_RIGHT);
    draw_filled_quarter_circle(renderer, x + r,     y + h - r, r, RRC_BOTTOM_LEFT);
    draw_filled_quarter_circle(renderer, x + w - r, y + h - r, r, RRC_BOTTOM_RIGHT);

    if (button->text_texture){
        float texW = 0.0f, texH = 0.0f;
        SDL_GetTextureSize(button->text_texture, &texW, &texH);

        if (texW > 0.0f && texH > 0.0f){
            SDL_FRect text_dest_rect;
            text_dest_rect.w = texW;
            text_dest_rect.h = texH;
            text_dest_rect.x = x + (w - texW) / 2.0f;
            text_dest_rect.y = y + (h - texH) / 2.0f;
            SDL_RenderTexture(renderer, button->text_texture, NULL, &text_dest_rect);
        }
    }

    // --- 5. Optional: Render Rounded Border ---
    // This would require a separate function like draw_quarter_circle_outline
    // and drawing connecting lines. Skipping for now.
}
