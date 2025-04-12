#include "widgets/widget_textarea.h"
#include "core/application.h"
#include "core/font_manager.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static void update_lines(TextAreaData* data) {
    data->line_count = 0;
    char* line_start = data->text;
    char* current = data->text;

    while (*current && data->line_count < MAX_LINES) {
        if (*current == '\n') {
            *current = '\0';  // Temporarily terminate the line
            data->lines[data->line_count++] = line_start;
            *current = '\n';  // Restore newline
            line_start = current + 1;
        }
        current++;
    }

    // Add the last line if it doesn't end with a newline
    if (*line_start && data->line_count < MAX_LINES) {
        data->lines[data->line_count++] = line_start;
    }
}

static void update_texture(Widget* widget, struct AppContext* context, SDL_Renderer* renderer) {
    TextAreaData* data = (TextAreaData*)widget->user_data;
    if (!data) return;

    // Clean up old texture if it exists
    if (data->text_texture) {
        SDL_DestroyTexture(data->text_texture);
        data->text_texture = NULL;
    }

    // Setup font configuration
    FontConfig font_config = {
        .family = "default",
        .size = (int)data->line_height,
        .weight = FONT_WEIGHT_NORMAL,
        .style = FONT_STYLE_NORMAL,
        .alignment = TEXT_ALIGN_LEFT
    };

    // Calculate total content height
    float content_width = widget->computed_rect.w - 2 * data->padding;
    float content_height = 0;
    
    // Create surfaces for each line
    SDL_Surface** line_surfaces = calloc(data->line_count, sizeof(SDL_Surface*));
    if (!line_surfaces) return;

    int max_width = 0;
    int total_height = 0;

    for (int i = 0; i < data->line_count; i++) {
        // Render line text
        if (data->wrap_text) {
            line_surfaces[i] = font_manager_render_text_wrapped(
                data->lines[i],
                &font_config,
                data->text_color,
                (int)content_width
            );
        } else {
            line_surfaces[i] = font_manager_render_text(
                data->lines[i],
                &font_config,
                data->text_color
            );
        }

        if (line_surfaces[i]) {
            if (line_surfaces[i]->w > max_width) {
                max_width = line_surfaces[i]->w;
            }
            total_height += line_surfaces[i]->h;
        }
    }

    // Create final texture
    SDL_Surface* combined = SDL_CreateSurface(
        max_width,
        total_height,
        SDL_PIXELFORMAT_RGBA32
    );

    if (combined) {
        // Fill with background color using color mod
        SDL_Color bg = data->background_color;
        SDL_SetSurfaceColorMod(combined, bg.r, bg.g, bg.b);
        SDL_SetSurfaceAlphaMod(combined, bg.a);
        SDL_FillSurfaceRect(combined, NULL, 0xFFFFFFFF);

        // Combine all line surfaces
        int y_offset = 0;
        for (int i = 0; i < data->line_count; i++) {
            if (line_surfaces[i]) {
                SDL_BlitSurface(line_surfaces[i], NULL, combined,
                    &(SDL_Rect){0, y_offset, line_surfaces[i]->w, line_surfaces[i]->h});
                y_offset += line_surfaces[i]->h;
            }
        }

        // Create final texture
        data->text_texture = SDL_CreateTextureFromSurface(renderer, combined);
        SDL_DestroySurface(combined);
    }

    // Cleanup line surfaces
    for (int i = 0; i < data->line_count; i++) {
        if (line_surfaces[i]) {
            SDL_DestroySurface(line_surfaces[i]);
        }
    }
    free(line_surfaces);

    // Update content size for scrolling
    if (data->scrollview) {
        scrollview_set_content_size(data->scrollview, max_width, total_height);
    }
    
    data->needs_update = false;
}

static void textarea_render(Widget* widget, struct AppContext* context, SDL_Renderer* renderer) {
    TextAreaData* data = (TextAreaData*)widget->user_data;
    if (!data) return;

    // Update texture if needed
    if (data->needs_update) {
        // Create surface for rendering
        SDL_Surface* surface = SDL_CreateSurface((int)widget->computed_rect.w, (int)widget->computed_rect.h, SDL_PIXELFORMAT_RGBA32);
        if (surface) {
            // Fill background using color mod
            SDL_SetSurfaceColorMod(surface, 
                data->background_color.r,
                data->background_color.g,
                data->background_color.b);
            SDL_SetSurfaceAlphaMod(surface, data->background_color.a);
            SDL_FillSurfaceRect(surface, NULL, 0xFFFFFFFF);
            
            // TODO: Add proper text rendering with SDL_ttf
            
            // Create texture from surface
            if (data->text_texture) {
                SDL_DestroyTexture(data->text_texture);
            }
            data->text_texture = SDL_CreateTextureFromSurface(renderer, surface);
            SDL_DestroySurface(surface);
            data->needs_update = false;
        }
    }

    // Render the texture
    if (data->text_texture) {
        SDL_RenderTexture(renderer, data->text_texture, NULL, &widget->computed_rect);
    }
}

static void handle_text_input(TextAreaData* data, const char* input) {
    size_t input_len = strlen(input);
    size_t current_len = strlen(data->text);
    
    if (current_len + input_len >= MAX_TEXTAREA_LENGTH) return;

    // Calculate insertion point
    size_t pos = 0;
    for (int i = 0; i < data->cursor_line; i++) {
        pos += strlen(data->lines[i]) + 1; // +1 for newline
    }
    pos += data->cursor_column;

    // Make room for new text
    memmove(&data->text[pos + input_len], &data->text[pos], current_len - pos + 1);
    memcpy(&data->text[pos], input, input_len);

    // Update cursor position
    for (size_t i = 0; i < input_len; i++) {
        if (input[i] == '\n') {
            data->cursor_line++;
            data->cursor_column = 0;
        } else {
            data->cursor_column++;
        }
    }

    update_lines(data);
    data->needs_update = true;
}

static bool textarea_handle_event(Widget* widget, struct AppContext* context, const SDL_Event* event) {
    TextAreaData* data = (TextAreaData*)widget->user_data;
    if (!data) return false;

    // Let ScrollView handle scroll events first
    if (data->scrollview && widget_handle_event_recursive(data->scrollview, context, event)) {
        return true;
    }

    switch (event->type) {
        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            // Use float coordinates
            SDL_FPoint mouse_pos = { event->button.x, event->button.y };
            bool was_focused = data->is_focused;
            data->is_focused = SDL_PointInRectFloat(&mouse_pos, &widget->computed_rect);
            
            if (data->is_focused && !was_focused) {
                SDL_StartTextInput(context->window);  // Add window parameter
                // Calculate cursor position from click
                float local_y = mouse_pos.y - (widget->computed_rect.y + data->padding);
                float local_x = mouse_pos.x - (widget->computed_rect.x + data->padding);
                data->cursor_line = (int)(local_y / data->line_height);
                data->cursor_column = (int)(local_x / 8); // Assuming fixed-width font
                if (data->cursor_line < 0) data->cursor_line = 0;
                if (data->cursor_line >= data->line_count) data->cursor_line = data->line_count - 1;
            } else if (!data->is_focused && was_focused) {
                SDL_StopTextInput(context->window);  // Add window parameter
            }
            
            return data->is_focused;
        }

        case SDL_EVENT_KEY_DOWN: {
            if (!data->is_focused) return false;

            switch (event->key.scancode) {  // Direct scancode access in SDL3
                case SDL_SCANCODE_RETURN:
                case SDL_SCANCODE_RETURN2:
                    handle_text_input(data, "\n");
                    return true;

                case SDL_SCANCODE_BACKSPACE:
                    if (data->cursor_column > 0) {
                        // Remove character in current line
                        size_t pos = strlen(data->lines[data->cursor_line]);
                        memmove(&data->lines[data->cursor_line][data->cursor_column - 1],
                               &data->lines[data->cursor_line][data->cursor_column],
                               pos - data->cursor_column + 1);
                        data->cursor_column--;
                    } else if (data->cursor_line > 0) {
                        // Join with previous line
                        data->cursor_line--;
                        data->cursor_column = strlen(data->lines[data->cursor_line]);
                    }
                    data->needs_update = true;
                    return true;

                case SDL_SCANCODE_DELETE:
                    if (data->cursor_column < strlen(data->lines[data->cursor_line])) {
                        // Remove character at cursor
                        size_t pos = strlen(data->lines[data->cursor_line]);
                        memmove(&data->lines[data->cursor_line][data->cursor_column],
                               &data->lines[data->cursor_line][data->cursor_column + 1],
                               pos - data->cursor_column);
                    } else if (data->cursor_line < data->line_count - 1) {
                        // Join with next line
                        strcat(data->lines[data->cursor_line], data->lines[data->cursor_line + 1]);
                        for (int i = data->cursor_line + 1; i < data->line_count - 1; i++) {
                            data->lines[i] = data->lines[i + 1];
                        }
                        data->line_count--;
                    }
                    data->needs_update = true;
                    return true;

                case SDL_SCANCODE_LEFT:
                    if (data->cursor_column > 0) {
                        data->cursor_column--;
                    } else if (data->cursor_line > 0) {
                        data->cursor_line--;
                        data->cursor_column = strlen(data->lines[data->cursor_line]);
                    }
                    return true;

                case SDL_SCANCODE_RIGHT:
                    if (data->cursor_column < strlen(data->lines[data->cursor_line])) {
                        data->cursor_column++;
                    } else if (data->cursor_line < data->line_count - 1) {
                        data->cursor_line++;
                        data->cursor_column = 0;
                    }
                    return true;

                case SDL_SCANCODE_UP:
                    if (data->cursor_line > 0) {
                        data->cursor_line--;
                        size_t line_len = strlen(data->lines[data->cursor_line]);
                        if (data->cursor_column > line_len) {
                            data->cursor_column = line_len;
                        }
                    }
                    return true;

                case SDL_SCANCODE_DOWN:
                    if (data->cursor_line < data->line_count - 1) {
                        data->cursor_line++;
                        size_t line_len = strlen(data->lines[data->cursor_line]);
                        if (data->cursor_column > line_len) {
                            data->cursor_column = line_len;
                        }
                    }
                    return true;

                case SDL_SCANCODE_HOME:
                    data->cursor_column = 0;
                    return true;

                case SDL_SCANCODE_END:
                    data->cursor_column = strlen(data->lines[data->cursor_line]);
                    return true;
            }
            break;
        }

        case SDL_EVENT_TEXT_INPUT: {
            if (!data->is_focused) return false;
            handle_text_input(data, event->text.text);
            return true;
        }
    }

    return false;
}

static void textarea_destroy(Widget* widget) {
    if (!widget) return;
    
    TextAreaData* data = (TextAreaData*)widget->user_data;
    if (data) {
        if (data->text_texture) {
            SDL_DestroyTexture(data->text_texture);
        }
        if (data->scrollview) {
            widget_destroy(data->scrollview);
        }
        free(data);
    }
    widget->user_data = NULL;
}

Widget* textarea_create(float x, float y, float w, float h, const char* initial_text) {
    Widget* textarea = widget_create(x, y, w, h);
    if (!textarea) return NULL;

    TextAreaData* data = (TextAreaData*)calloc(1, sizeof(TextAreaData));
    if (!data) {
        widget_destroy(textarea);
        return NULL;
    }

    // Create ScrollView for content
    data->scrollview = scrollview_create(x, y, w, h);
    if (!data->scrollview) {
        free(data);
        widget_destroy(textarea);
        return NULL;
    }

    // Initialize data
    if (initial_text) {
        strncpy(data->text, initial_text, MAX_TEXTAREA_LENGTH - 1);
    }
    update_lines(data);

    data->cursor_line = 0;
    data->cursor_column = 0;
    data->selection_start_line = -1;
    data->selection_start_column = -1;
    data->selection_end_line = -1;
    data->selection_end_column = -1;
    data->is_focused = false;
    data->wrap_text = false;
    data->text_color = (SDL_Color){0, 0, 0, 255};
    data->background_color = (SDL_Color){255, 255, 255, 255};
    data->border_color = (SDL_Color){200, 200, 200, 255};
    data->selection_color = (SDL_Color){51, 153, 255, 128};
    data->border_width = 1;
    data->padding = 5;
    data->line_height = 20;
    data->text_texture = NULL;
    data->needs_update = true;

    textarea->user_data = data;
    textarea->render = textarea_render;
    textarea->handle_event = textarea_handle_event;
    textarea->destroy = textarea_destroy;

    // Add ScrollView as child
    widget_add_child(textarea, data->scrollview);

    return textarea;
}

void textarea_set_text(Widget* textarea, const char* text) {
    if (!textarea || !textarea->user_data) return;
    
    TextAreaData* data = (TextAreaData*)textarea->user_data;
    strncpy(data->text, text ? text : "", MAX_TEXTAREA_LENGTH - 1);
    update_lines(data);
    data->cursor_line = 0;
    data->cursor_column = 0;
    data->needs_update = true;
}

const char* textarea_get_text(const Widget* textarea) {
    if (!textarea || !textarea->user_data) return NULL;
    return ((TextAreaData*)textarea->user_data)->text;
}

void textarea_clear(Widget* textarea) {
    if (!textarea || !textarea->user_data) return;
    
    TextAreaData* data = (TextAreaData*)textarea->user_data;
    data->text[0] = '\0';
    data->line_count = 0;
    data->cursor_line = 0;
    data->cursor_column = 0;
    data->needs_update = true;
}

void textarea_set_colors(Widget* textarea, SDL_Color text, SDL_Color bg, SDL_Color border) {
    if (!textarea || !textarea->user_data) return;
    
    TextAreaData* data = (TextAreaData*)textarea->user_data;
    data->text_color = text;
    data->background_color = bg;
    data->border_color = border;
    data->needs_update = true;
}

void textarea_set_border_width(Widget* textarea, float width) {
    if (!textarea || !textarea->user_data) return;
    
    TextAreaData* data = (TextAreaData*)textarea->user_data;
    data->border_width = width;
}

void textarea_set_padding(Widget* textarea, float padding) {
    if (!textarea || !textarea->user_data) return;
    
    TextAreaData* data = (TextAreaData*)textarea->user_data;
    data->padding = padding;
    data->needs_update = true;
}

void textarea_set_line_height(Widget* textarea, float height) {
    if (!textarea || !textarea->user_data) return;
    
    TextAreaData* data = (TextAreaData*)textarea->user_data;
    data->line_height = height;
    data->needs_update = true;
}

void textarea_set_wrap(Widget* textarea, bool wrap) {
    if (!textarea || !textarea->user_data) return;
    
    TextAreaData* data = (TextAreaData*)textarea->user_data;
    data->wrap_text = wrap;
    data->needs_update = true;
}

void textarea_set_cursor_position(Widget* textarea, int line, int column) {
    if (!textarea || !textarea->user_data) return;
    
    TextAreaData* data = (TextAreaData*)textarea->user_data;
    if (line < 0) line = 0;
    if (line >= data->line_count) line = data->line_count - 1;
    
    size_t line_len = strlen(data->lines[line]);
    if (column < 0) column = 0;
    if (column > line_len) column = line_len;
    
    data->cursor_line = line;
    data->cursor_column = column;
}

void textarea_select_all(Widget* textarea) {
    if (!textarea || !textarea->user_data) return;
    
    TextAreaData* data = (TextAreaData*)textarea->user_data;
    data->selection_start_line = 0;
    data->selection_start_column = 0;
    data->selection_end_line = data->line_count - 1;
    data->selection_end_column = strlen(data->lines[data->line_count - 1]);
}

void textarea_clear_selection(Widget* textarea) {
    if (!textarea || !textarea->user_data) return;
    
    TextAreaData* data = (TextAreaData*)textarea->user_data;
    data->selection_start_line = -1;
    data->selection_start_column = -1;
    data->selection_end_line = -1;
    data->selection_end_column = -1;
}