#ifndef FONT_MANAGER_H
#define FONT_MANAGER_H

#include <SDL3/SDL_pixels.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdbool.h>

// Font weight enumeration
typedef enum {
    FONT_WEIGHT_NORMAL,
    FONT_WEIGHT_BOLD
} FontWeight;

// Font style enumeration
typedef enum {
    FONT_STYLE_NORMAL,
    FONT_STYLE_ITALIC,
    FONT_STYLE_UNDERLINE
} FontStyle;

// Text alignment options
typedef enum {
    TEXT_ALIGN_LEFT,
    TEXT_ALIGN_CENTER,
    TEXT_ALIGN_RIGHT
} TextAlignment;

// Font configuration
typedef struct {
    const char* family;
    int size;
    FontWeight weight;
    FontStyle style;
    TextAlignment alignment;
} FontConfig;

// Initialize and cleanup the font system
bool font_system_init(void);
void font_system_cleanup(void);

// Load and manage fonts
bool font_manager_load_font(const char* path, const char* family);
TTF_Font* font_manager_get_font(const FontConfig* config);

// Text rendering functions
SDL_Surface* font_manager_render_text(const char* text, const FontConfig* config, SDL_Color color);
SDL_Surface* font_manager_render_text_wrapped(const char* text, const FontConfig* config, 
                                            SDL_Color color, int wrap_length);

// Measurement functions
void font_manager_measure_text(const char* text, const FontConfig* config,
                             int* width, int* height);
int font_manager_get_line_height(const FontConfig* config);

#endif // FONT_MANAGER_H