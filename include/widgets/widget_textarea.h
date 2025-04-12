#ifndef WIDGET_TEXTAREA_H
#define WIDGET_TEXTAREA_H

#include "../core/widget_base.h"
#include "../widgets/widget_scrollview.h"
#include <SDL3/SDL_pixels.h>
#include <stdbool.h>

#define MAX_TEXTAREA_LENGTH 4096
#define MAX_LINES 256

typedef struct {
    char text[MAX_TEXTAREA_LENGTH];
    char* lines[MAX_LINES];
    int line_count;
    int cursor_line;
    int cursor_column;
    int selection_start_line;
    int selection_start_column;
    int selection_end_line;
    int selection_end_column;
    bool is_focused;
    bool wrap_text;
    SDL_Color text_color;
    SDL_Color background_color;
    SDL_Color border_color;
    SDL_Color selection_color;
    float border_width;
    float padding;
    float line_height;
    Widget* scrollview;  // ScrollView widget for handling overflow
    SDL_Texture* text_texture;
    bool needs_update;
} TextAreaData;

// Create a TextArea widget
Widget* textarea_create(float x, float y, float w, float h, const char* initial_text);

// Text manipulation
void textarea_set_text(Widget* textarea, const char* text);
const char* textarea_get_text(const Widget* textarea);
void textarea_clear(Widget* textarea);
void textarea_insert_text(Widget* textarea, const char* text);
void textarea_delete_selection(Widget* textarea);

// Styling
void textarea_set_colors(Widget* textarea, SDL_Color text, SDL_Color bg, SDL_Color border);
void textarea_set_border_width(Widget* textarea, float width);
void textarea_set_padding(Widget* textarea, float padding);
void textarea_set_line_height(Widget* textarea, float height);
void textarea_set_wrap(Widget* textarea, bool wrap);

// Selection and cursor
void textarea_set_cursor_position(Widget* textarea, int line, int column);
void textarea_select_all(Widget* textarea);
void textarea_clear_selection(Widget* textarea);

#endif // WIDGET_TEXTAREA_H