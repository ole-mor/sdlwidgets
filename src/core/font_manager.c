#include "core/font_manager.h"
#include <stdlib.h>
#include <string.h>

#define MAX_FONTS 32
#define MAX_FAMILY_LENGTH 64

typedef struct {
    char family[MAX_FAMILY_LENGTH];
    TTF_Font* normal;
    TTF_Font* bold;
} FontEntry;

static struct {
    FontEntry fonts[MAX_FONTS];
    int font_count;
    bool initialized;
} font_manager_state;

bool font_system_init(void) {
    if (font_manager_state.initialized) return true;
    
    if (TTF_Init() < 0) {
        return false;
    }
    
    font_manager_state.font_count = 0;
    font_manager_state.initialized = true;
    return true;
}

void font_system_cleanup(void) {
    if (!font_manager_state.initialized) return;
    
    for (int i = 0; i < font_manager_state.font_count; i++) {
        FontEntry* entry = &font_manager_state.fonts[i];
        if (entry->normal) TTF_CloseFont(entry->normal);
        if (entry->bold) TTF_CloseFont(entry->bold);
    }
    
    TTF_Quit();
    font_manager_state.initialized = false;
    font_manager_state.font_count = 0;
}

static FontEntry* find_font_entry(const char* family) {
    for (int i = 0; i < font_manager_state.font_count; i++) {
        if (strcmp(font_manager_state.fonts[i].family, family) == 0) {
            return &font_manager_state.fonts[i];
        }
    }
    return NULL;
}

bool font_manager_load_font(const char* path, const char* family) {
    if (!font_manager_state.initialized || !path || !family ||
        font_manager_state.font_count >= MAX_FONTS) return false;
    
    // Check if font family already exists
    if (find_font_entry(family)) return false;
    
    // Create new font entry
    FontEntry* entry = &font_manager_state.fonts[font_manager_state.font_count];
    strncpy(entry->family, family, MAX_FAMILY_LENGTH - 1);
    
    // Load normal and bold variants
    entry->normal = TTF_OpenFont(path, 16); // Default size, will be scaled as needed
    if (!entry->normal) return false;
    
    entry->bold = TTF_OpenFont(path, 16);
    if (!entry->bold) {
        TTF_CloseFont(entry->normal);
        return false;
    }
    TTF_SetFontStyle(entry->bold, TTF_STYLE_BOLD);
    
    font_manager_state.font_count++;
    return true;
}

TTF_Font* font_manager_get_font(const FontConfig* config) {
    if (!config) return NULL;
    
    FontEntry* entry = find_font_entry(config->family);
    if (!entry) return NULL;
    
    TTF_Font* font = (config->weight == FONT_WEIGHT_BOLD) ? entry->bold : entry->normal;
    TTF_SetFontSize(font, config->size);
    
    int style = TTF_STYLE_NORMAL;
    if (config->style == FONT_STYLE_ITALIC) style |= TTF_STYLE_ITALIC;
    if (config->style == FONT_STYLE_UNDERLINE) style |= TTF_STYLE_UNDERLINE;
    TTF_SetFontStyle(font, style);
    
    return font;
}

SDL_Surface* font_manager_render_text(const char* text, const FontConfig* config, SDL_Color color) {
    if (!text || !config) return NULL;
    
    TTF_Font* font = font_manager_get_font(config);
    if (!font) return NULL;
    
    SDL_Surface* surface = NULL;
    switch (config->alignment) {
        case TEXT_ALIGN_LEFT:
            surface = TTF_RenderUTF8_Blended(font, text, color, SDL_COLORSPACE_SRGB);
            break;
            
        case TEXT_ALIGN_CENTER:
        case TEXT_ALIGN_RIGHT: {
            // For aligned text, we need to calculate the text width
            int text_width = 0, text_height = 0;
            if (TTF_MeasureText(font, text, -1, &text_width, &text_height) != 0) {
                return NULL;
            }
            
            // Create a surface with the measured width
            surface = TTF_RenderUTF8_Blended(font, text, color, SDL_COLORSPACE_SRGB);
            if (!surface) break;
            
            // Create a new surface with padding for alignment
            SDL_Surface* aligned = SDL_CreateSurface(
                text_width,
                surface->h,
                SDL_PIXELFORMAT_RGBA32
            );
            if (!aligned) {
                SDL_DestroySurface(surface);
                return NULL;
            }
            
            // Calculate offset for alignment
            int x_offset = (config->alignment == TEXT_ALIGN_CENTER) ?
                (aligned->w - surface->w) / 2 :
                aligned->w - surface->w;
            
            // Copy rendered text to aligned position
            SDL_BlitSurface(surface, NULL, aligned,
                &(SDL_Rect){x_offset, 0, surface->w, surface->h});
            
            SDL_DestroySurface(surface);
            surface = aligned;
            break;
        }
    }
    
    return surface;
}

SDL_Surface* font_manager_render_text_wrapped(const char* text, const FontConfig* config,
                                            SDL_Color color, int wrap_length) {
    if (!text || !config) return NULL;
    
    TTF_Font* font = font_manager_get_font(config);
    if (!font) return NULL;
    
    return TTF_RenderUTF8_Blended_Wrapped(font, text, color, wrap_length, SDL_COLORSPACE_SRGB);
}

void font_manager_measure_text(const char* text, const FontConfig* config,
                             int* width, int* height) {
    if (!text || !config || (!width && !height)) return;
    
    TTF_Font* font = font_manager_get_font(config);
    if (!font) return;
    
    TTF_MeasureText(font, text, -1, width, height);
}

int font_manager_get_line_height(const FontConfig* config) {
    if (!config) return 0;
    
    TTF_Font* font = font_manager_get_font(config);
    if (!font) return 0;
    
    return TTF_GetFontLineSkip(font);
}