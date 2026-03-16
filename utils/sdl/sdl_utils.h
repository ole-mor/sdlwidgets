#ifndef SDL_UTILS_H
#define SDL_UTILS_H

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdbool.h>

typedef struct {
    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font;
    bool is_running;
} SDLContext;

// Initialize SDL systems and create window/renderer
SDLContext* SDL_CreateContext(const char* title, int width, int height);

// Clean up SDL resources
void SDL_DestroyContext(SDLContext* context);

// Set the application/window icon
void SDL_SetAppIcon(SDL_Window* window, const char* path);

#endif // SDL_UTILS_H