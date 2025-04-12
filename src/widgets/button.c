#include "widgets/button.h"
#include "core/application.h"
#include "core/font_manager.h"
#include <stdlib.h>
#include <string.h>

static void update_texture(Widget* widget, SDL_Renderer* renderer) {
    ButtonData* data = (ButtonData*)widget->user_data;
    if (!data || !data->label) return;

    // Clean up old texture
    if (data->text_texture) {
        SDL_DestroyTexture(data->text_texture);
        data->text_texture = NULL;
    }

    // Setup font configuration
    FontConfig font_config = {
        .family = "default",
        .size = 16,
        .weight = FONT_WEIGHT_NORMAL,
        .style = FONT_STYLE_NORMAL,
        .alignment = TEXT_ALIGN_CENTER  // Buttons typically have centered text
    };

    // Use current color based on state
    SDL_Color current_color = data->text_color;
    if (!data->enabled) {
        // Make text appear disabled
        current_color.r = (current_color.r + 128) / 2;
        current_color.g = (current_color.g + 128) / 2;
        current_color.b = (current_color.b + 128) / 2;
        current_color.a = current_color.a / 2;
    }

    // Render text
    SDL_Surface* text_surface = font_manager_render_text(
        data->label,
        &font_config,
        current_color
    );

    if (text_surface) {
        data->text_texture = SDL_CreateTextureFromSurface(renderer, text_surface);
        SDL_DestroySurface(text_surface);

        // Store text dimensions for centering
        data->text_width = text_surface->w;
        data->text_height = text_surface->h;
    }
    
    data->needs_update = false;
}

static void button_render(Widget* widget, struct AppContext* context, SDL_Renderer* renderer) {
    ButtonData* data = (ButtonData*)widget->user_data;
    if (!data) return;

    // Draw button background based on state
    SDL_Color bg_color = data->background_color;
    if (!data->enabled) {
        // Make background appear disabled
        bg_color.r = (bg_color.r + 192) / 2;
        bg_color.g = (bg_color.g + 192) / 2;
        bg_color.b = (bg_color.b + 192) / 2;
    } else if (data->is_pressed) {
        // Darken background when pressed
        bg_color.r = bg_color.r * 0.8;
        bg_color.g = bg_color.g * 0.8;
        bg_color.b = bg_color.b * 0.8;
    } else if (data->is_hovered) {
        // Lighten background when hovered
        bg_color.r = bg_color.r * 1.2 > 255 ? 255 : bg_color.r * 1.2;
        bg_color.g = bg_color.g * 1.2 > 255 ? 255 : bg_color.g * 1.2;
        bg_color.b = bg_color.b * 1.2 > 255 ? 255 : bg_color.b * 1.2;
    }

    SDL_SetRenderDrawColor(renderer, bg_color.r, bg_color.g, bg_color.b, bg_color.a);
    SDL_RenderFillRect(renderer, &widget->computed_rect);

    // Draw border
    if (data->border_width > 0) {
        SDL_SetRenderDrawColor(renderer,
            data->border_color.r,
            data->border_color.g,
            data->border_color.b,
            data->border_color.a);

        SDL_FRect border = {
            widget->computed_rect.x,
            widget->computed_rect.y,
            widget->computed_rect.w,
            data->border_width
        };
        SDL_RenderFillRect(renderer, &border);

        border.y = widget->computed_rect.y + widget->computed_rect.h - data->border_width;
        SDL_RenderFillRect(renderer, &border);

        border = (SDL_FRect){
            widget->computed_rect.x,
            widget->computed_rect.y,
            data->border_width,
            widget->computed_rect.h
        };
        SDL_RenderFillRect(renderer, &border);

        border.x = widget->computed_rect.x + widget->computed_rect.w - data->border_width;
        SDL_RenderFillRect(renderer, &border);
    }

    // Update and draw text
    if (data->needs_update) {
        update_texture(widget, renderer);
    }

    if (data->text_texture) {
        // Center text in button
        SDL_FRect text_rect = {
            widget->computed_rect.x + (widget->computed_rect.w - data->text_width) / 2,
            widget->computed_rect.y + (widget->computed_rect.h - data->text_height) / 2,
            data->text_width,
            data->text_height
        };
        SDL_RenderTexture(renderer, data->text_texture, NULL, &text_rect);
    }
}

static bool button_handle_event(Widget* widget, struct AppContext* context, const SDL_Event* event) {
    ButtonData* data = (ButtonData*)widget->user_data;
    if (!data || !data->enabled) return false;

    switch (event->type) {
        case SDL_EVENT_MOUSE_MOTION: {
            // Use float coordinates
            SDL_FPoint mouse_pos = { event->motion.x, event->motion.y };
            bool was_hovered = data->is_hovered;
            data->is_hovered = SDL_PointInRectFloat(&mouse_pos, &widget->computed_rect);
            
            if (was_hovered != data->is_hovered) {
                data->needs_update = true;
            }
            return data->is_hovered;
        }

        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            if (event->button.button == SDL_BUTTON_LEFT) {
                // Use float coordinates
                SDL_FPoint mouse_pos = { event->button.x, event->button.y };
                if (SDL_PointInRectFloat(&mouse_pos, &widget->computed_rect)) {
                    data->is_pressed = true;
                    data->needs_update = true;
                    return true;
                }
            }
            break;
        }

        case SDL_EVENT_MOUSE_BUTTON_UP: {
            if (event->button.button == SDL_BUTTON_LEFT && data->is_pressed) {
                // Use float coordinates
                SDL_FPoint mouse_pos = { event->button.x, event->button.y };
                data->is_pressed = false;
                data->needs_update = true;

                // If mouse is still over the button, trigger callback
                if (SDL_PointInRectFloat(&mouse_pos, &widget->computed_rect)) {
                    if (data->click_callback) {
                        data->click_callback(widget, data->callback_data);
                    }
                    return true;
                }
            }
            break;
        }
    }

    return false;
}

static void button_destroy(Widget* widget) {
    if (!widget) return;
    
    ButtonData* data = (ButtonData*)widget->user_data;
    if (data) {
        if (data->label) free(data->label);
        if (data->text_texture) SDL_DestroyTexture(data->text_texture);
        free(data);
    }
    widget->user_data = NULL;
}

Widget* button_create(float x, float y, float w, float h, const char* label) {
    Widget* button = widget_create(x, y, w, h);
    if (!button) return NULL;

    ButtonData* data = (ButtonData*)calloc(1, sizeof(ButtonData));
    if (!data) {
        widget_destroy(button);
        return NULL;
    }

    // Initialize data
    data->label = label ? strdup(label) : NULL;
    data->enabled = true;
    data->is_hovered = false;
    data->is_pressed = false;
    data->text_color = (SDL_Color){0, 0, 0, 255};
    data->background_color = (SDL_Color){240, 240, 240, 255};
    data->border_color = (SDL_Color){200, 200, 200, 255};
    data->border_width = 1;
    data->text_texture = NULL;
    data->text_width = 0;
    data->text_height = 0;
    data->needs_update = true;
    data->click_callback = NULL;
    data->callback_data = NULL;

    button->user_data = data;
    button->render = button_render;
    button->handle_event = button_handle_event;
    button->destroy = button_destroy;

    return button;
}

void button_set_label(Widget* button, const char* label) {
    if (!button || !button->user_data) return;
    
    ButtonData* data = (ButtonData*)button->user_data;
    if (data->label) free(data->label);
    data->label = label ? strdup(label) : NULL;
    data->needs_update = true;
}

void button_set_enabled(Widget* button, bool enabled) {
    if (!button || !button->user_data) return;
    
    ButtonData* data = (ButtonData*)button->user_data;
    if (data->enabled != enabled) {
        data->enabled = enabled;
        data->needs_update = true;
    }
}

void button_set_colors(Widget* button, SDL_Color text, SDL_Color bg, SDL_Color border) {
    if (!button || !button->user_data) return;
    
    ButtonData* data = (ButtonData*)button->user_data;
    data->text_color = text;
    data->background_color = bg;
    data->border_color = border;
    data->needs_update = true;
}

void button_set_border_width(Widget* button, float width) {
    if (!button || !button->user_data) return;
    
    ButtonData* data = (ButtonData*)button->user_data;
    data->border_width = width;
}

void button_set_click_callback(Widget* button, ButtonClickCallback callback, void* user_data) {
    if (!button || !button->user_data) return;
    
    ButtonData* data = (ButtonData*)button->user_data;
    data->click_callback = callback;
    data->callback_data = user_data;
}
