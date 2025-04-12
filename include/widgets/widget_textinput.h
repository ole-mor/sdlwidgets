#ifndef WIDGET_TEXTINPUT_H
#define WIDGET_TEXTINPUT_H

#include "../core/widget_base.h"
#include <SDL3/SDL_pixels.h>
#include <stdbool.h>

#define MAX_INPUT_LENGTH 256

typedef struct {
    char text[MAX_INPUT_LENGTH];
    int cursor_position;
    int selection_start;
    int selection_end;
    bool is_focused;
    bool is_password;
    SDL_Color text_color;
    SDL_Color background_color;
    SDL_Color border_color;
    SDL_Color selection_color;
    float border_width;
    float padding;
    SDL_Texture* text_texture;
    bool needs_update;
} TextInputData;

// Create a TextInput widget
Widget* textinput_create(float x, float y, float w, float h, const char* initial_text);

// Text manipulation
void textinput_set_text(Widget* input, const char* text);
const char* textinput_get_text(const Widget* input);
void textinput_clear(Widget* input);

// Styling
void textinput_set_colors(Widget* input, SDL_Color text, SDL_Color bg, SDL_Color border);
void textinput_set_border_width(Widget* input, float width);
void textinput_set_padding(Widget* input, float padding);

// Password mode
void textinput_set_password_mode(Widget* input, bool enabled);

// Selection and cursor
void textinput_set_cursor_position(Widget* input, int position);
void textinput_select_all(Widget* input);
void textinput_clear_selection(Widget* input);

#endif // WIDGET_TEXTINPUT_H