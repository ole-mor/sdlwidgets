#include "sdl_utils.h"
#include <SDL3/SDL_log.h>
#include <SDL3_image/SDL_image.h>

SDLContext* SDL_CreateContext(const char* title, int width, int height) {
    SDLContext* context = (SDLContext*)SDL_malloc(sizeof(SDLContext));
    if (!context) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to allocate SDL context");
        return NULL;
    }

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL could not initialize! SDL_Error: %s", SDL_GetError());
        SDL_free(context);
        return NULL;
    }

    if (!TTF_Init()) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_ttf could not initialize! TTF_Error: %s", SDL_GetError());
        SDL_Quit();
        SDL_free(context);
        return NULL;
    }

    context->window = SDL_CreateWindow(title, width, height, SDL_WINDOW_RESIZABLE);
    if (!context->window) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Window could not be created! SDL_Error: %s", SDL_GetError());
        TTF_Quit();
        SDL_Quit();
        SDL_free(context);
        return NULL;
    }

    context->renderer = SDL_CreateRenderer(context->window, NULL);
    if (!context->renderer) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Renderer could not be created! SDL_Error: %s", SDL_GetError());
        SDL_DestroyWindow(context->window);
        TTF_Quit();
        SDL_Quit();
        SDL_free(context);
        return NULL;
    }

    context->font = TTF_OpenFont("assets/fonts/Assistant-Regular.ttf", 16);
    if (!context->font) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to load font! TTF_Error: %s", SDL_GetError());
        SDL_DestroyRenderer(context->renderer);
        SDL_DestroyWindow(context->window);
        TTF_Quit();
        SDL_Quit();
        SDL_free(context);
        return NULL;
    }

    context->is_running = true;
    return context;
}

void SDL_DestroyContext(SDLContext* context) {
    if (!context) return;

    if (context->font) {
        TTF_CloseFont(context->font);
    }
    if (context->renderer) {
        SDL_DestroyRenderer(context->renderer);
    }
    if (context->window) {
        SDL_DestroyWindow(context->window);
    }

    TTF_Quit();
    SDL_Quit();
    SDL_free(context);
}

void SDL_SetAppIcon(SDL_Window* window, const char* path) {
    if (!window || !path) return;

    SDL_Surface* icon_surface = IMG_Load(path);
    if (icon_surface) {
        SDL_SetWindowIcon(window, icon_surface);
        SDL_DestroySurface(icon_surface);
    } else {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to load icon at %s: %s", path, SDL_GetError());
    }
}