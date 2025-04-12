#include "widgets/widget_textinput.h"
#include "core/application.h" // Include for AppContext
#include "core/font_manager.h"  // Include for FontConfig
#include <stdlib.h>
#include <string.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_log.h>

static void update_texture(Widget* widget, SDL_Renderer* renderer) {
    TextInputData* data = (TextInputData*)widget->user_data;
    if (!data) return;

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
        .alignment = TEXT_ALIGN_LEFT
    };

    // Create display text (handle password mode)
    char display_text[MAX_INPUT_LENGTH];
    if (data->is_password) {
        size_t len = strlen(data->text);
        for (size_t i = 0; i < len; i++) {
            display_text[i] = '*';
        }
        display_text[len] = '\0';
    }

    // Render text
    SDL_Surface* text_surface = font_manager_render_text(
        data->is_password ? display_text : data->text,
        &font_config,
        data->text_color
    );

    if (text_surface) {
        data->text_texture = SDL_CreateTextureFromSurface(renderer, text_surface);
        SDL_DestroySurface(text_surface);
    }
    
    data->needs_update = false;
}

static void textinput_render(Widget* widget, struct AppContext* context, SDL_Renderer* renderer) {
    TextInputData* data = (TextInputData*)widget->user_data;
    if (!data) return;

    // Draw background
    SDL_SetRenderDrawColor(renderer,
        data->background_color.r,
        data->background_color.g,
        data->background_color.b,
        data->background_color.a);
    SDL_RenderFillRect(renderer, &widget->computed_rect);

    // Draw border
    if (data->border_width > 0) {
        SDL_SetRenderDrawColor(renderer,
            data->border_color.r,
            data->border_color.g,
            data->border_color.b,
            data->border_color.a);

        // Top border
        SDL_FRect border = {
            widget->computed_rect.x,
            widget->computed_rect.y,
            widget->computed_rect.w,
            data->border_width
        };
        SDL_RenderFillRect(renderer, &border);

        // Bottom border
        border.y = widget->computed_rect.y + widget->computed_rect.h - data->border_width;
        SDL_RenderFillRect(renderer, &border);

        // Left border
        border = (SDL_FRect){
            widget->computed_rect.x,
            widget->computed_rect.y,
            data->border_width,
            widget->computed_rect.h
        };
        SDL_RenderFillRect(renderer, &border);

        // Right border
        border.x = widget->computed_rect.x + widget->computed_rect.w - data->border_width;
        SDL_RenderFillRect(renderer, &border);
    }

    // Update and render text texture if needed
    if (data->needs_update) {
        update_texture(widget, renderer);
    }

    if (data->text_texture) {
        SDL_FRect text_rect = {
            widget->computed_rect.x + data->padding,
            widget->computed_rect.y + data->padding,
            widget->computed_rect.w - 2 * data->padding,
            widget->computed_rect.h - 2 * data->padding
        };
        SDL_RenderTexture(renderer, data->text_texture, NULL, &text_rect);
    }

    // Draw cursor when focused
    if (data->is_focused) {
        // TODO: Calculate proper cursor position based on text metrics
        float cursor_x = widget->computed_rect.x + data->padding + 2;
        SDL_FRect cursor = {
            cursor_x,
            widget->computed_rect.y + data->padding,
            1, // Width of cursor
            widget->computed_rect.h - 2 * data->padding
        };

        SDL_SetRenderDrawColor(renderer,
            data->text_color.r,
            data->text_color.g,
            data->text_color.b,
            data->text_color.a);
        SDL_RenderFillRect(renderer, &cursor);
    }
}

static bool textinput_handle_event(Widget* widget, struct AppContext* context, const SDL_Event* event) {
    TextInputData* data = (TextInputData*)widget->user_data;
    if (!data || !context) return false;

    switch (event->type) {
        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            SDL_FPoint mouse_pos = { event->button.x, event->button.y };
            bool was_focused = data->is_focused;
            data->is_focused = SDL_PointInRectFloat(&mouse_pos, &widget->computed_rect);
            
            if (data->is_focused && !was_focused) {
                SDL_StartTextInput(context->window);
            } else if (!data->is_focused && was_focused) {
                SDL_StopTextInput(context->window);
            }
            
            return data->is_focused;
        }

        case SDL_EVENT_KEY_DOWN: {
            if (!data->is_focused) return false;

            SDL_Keycode keycode = event->key.key; // Corrected: Use event->key.key for SDL3
            switch (keycode) {
                case SDLK_BACKSPACE:
                    if (data->cursor_position > 0) {
                        memmove(&data->text[data->cursor_position - 1],
                               &data->text[data->cursor_position],
                               strlen(&data->text[data->cursor_position]) + 1);
                        data->cursor_position--;
                        data->needs_update = true;
                    }
                    return true;

                case SDLK_DELETE:
                    if (data->text[data->cursor_position]) {
                        memmove(&data->text[data->cursor_position],
                               &data->text[data->cursor_position + 1],
                               strlen(&data->text[data->cursor_position + 1]) + 1);
                        data->needs_update = true;
                    }
                    return true;

                case SDLK_LEFT:
                    if (data->cursor_position > 0) {
                        data->cursor_position--;
                    }
                    return true;

                case SDLK_RIGHT:
                    if (data->text[data->cursor_position]) {
                        data->cursor_position++;
                    }
                    return true;

                case SDLK_HOME:
                    data->cursor_position = 0;
                    return true;

                case SDLK_END:
                    data->cursor_position = strlen(data->text);
                    return true;
            }
            break;
        }

        case SDL_EVENT_TEXT_INPUT: {
            if (!data->is_focused) return false;

            size_t text_len = strlen(data->text);
            size_t input_len = strlen(event->text.text);
            
            if (text_len + input_len < MAX_INPUT_LENGTH) {
                // Make room for new text
                memmove(&data->text[data->cursor_position + input_len],
                       &data->text[data->cursor_position],
                       text_len - data->cursor_position + 1);
                
                // Insert new text
                memcpy(&data->text[data->cursor_position],
                      event->text.text,
                      input_len);
                
                data->cursor_position += input_len;
                data->needs_update = true;
            }
            return true;
        }
    }

    return false;
}

static void textinput_destroy(Widget* widget) {
    if (!widget) return;
    
    TextInputData* data = (TextInputData*)widget->user_data;
    if (data) {
        if (data->text_texture) {
            SDL_DestroyTexture(data->text_texture);
        }
        free(data);
    }
    widget->user_data = NULL;
}

Widget* textinput_create(float x, float y, float w, float h, const char* initial_text) {
    Widget* input = widget_create(x, y, w, h);
    if (!input) return NULL;

    TextInputData* data = (TextInputData*)calloc(1, sizeof(TextInputData));
    if (!data) {
        widget_destroy(input);
        return NULL;
    }

    // Initialize data
    if (initial_text) {
        strncpy(data->text, initial_text, MAX_INPUT_LENGTH - 1);
        data->cursor_position = strlen(data->text);
    }

    data->selection_start = -1;
    data->selection_end = -1;
    data->is_focused = false;
    data->is_password = false;
    data->text_color = (SDL_Color){0, 0, 0, 255};
    data->background_color = (SDL_Color){255, 255, 255, 255};
    data->border_color = (SDL_Color){200, 200, 200, 255};
    data->selection_color = (SDL_Color){51, 153, 255, 255};
    data->border_width = 1;
    data->padding = 5;
    data->text_texture = NULL;
    data->needs_update = true;

    input->user_data = data;
    input->render = textinput_render;
    input->handle_event = textinput_handle_event;
    input->destroy = textinput_destroy;

    return input;
}

void textinput_set_text(Widget* input, const char* text) {
    if (!input || !input->user_data) return;
    
    TextInputData* data = (TextInputData*)input->user_data;
    strncpy(data->text, text ? text : "", MAX_INPUT_LENGTH - 1);
    data->cursor_position = strlen(data->text);
    data->needs_update = true;
}

const char* textinput_get_text(const Widget* input) {
    if (!input || !input->user_data) return NULL;
    return ((TextInputData*)input->user_data)->text;
}

void textinput_clear(Widget* input) {
    if (!input || !input->user_data) return;
    
    TextInputData* data = (TextInputData*)input->user_data;
    data->text[0] = '\0';
    data->cursor_position = 0;
    data->needs_update = true;
}

void textinput_set_colors(Widget* input, SDL_Color text, SDL_Color bg, SDL_Color border) {
    if (!input || !input->user_data) return;
    
    TextInputData* data = (TextInputData*)input->user_data;
    data->text_color = text;
    data->background_color = bg;
    data->border_color = border;
    data->needs_update = true;
}

void textinput_set_border_width(Widget* input, float width) {
    if (!input || !input->user_data) return;
    
    TextInputData* data = (TextInputData*)input->user_data;
    data->border_width = width;
}

void textinput_set_padding(Widget* input, float padding) {
    if (!input || !input->user_data) return;
    
    TextInputData* data = (TextInputData*)input->user_data;
    data->padding = padding;
    data->needs_update = true;
}

void textinput_set_password_mode(Widget* input, bool enabled) {
    if (!input || !input->user_data) return;
    
    TextInputData* data = (TextInputData*)input->user_data;
    data->is_password = enabled;
    data->needs_update = true;
}

void textinput_set_cursor_position(Widget* input, int position) {
    if (!input || !input->user_data) return;
    
    TextInputData* data = (TextInputData*)input->user_data;
    size_t text_len = strlen(data->text);
    if (position < 0) position = 0;
    if (position > text_len) position = text_len;
    data->cursor_position = position;
}

void textinput_select_all(Widget* input) {
    if (!input || !input->user_data) return;
    
    TextInputData* data = (TextInputData*)input->user_data;
    data->selection_start = 0;
    data->selection_end = strlen(data->text);
}

void textinput_clear_selection(Widget* input) {
    if (!input || !input->user_data) return;
    
    TextInputData* data = (TextInputData*)input->user_data;
    data->selection_start = -1;
    data->selection_end = -1;
}