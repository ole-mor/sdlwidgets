#include "CoreView/components/image.h"
#include <SDL3_image/SDL_image.h>
#include <SDL3/SDL_log.h>
#include <stdlib.h>
#include <string.h>

Image* create_image(
    SDL_Renderer* renderer,
    SDL_FRect rect,
    const char* path,
    void* user_data
) {
    if (!renderer || !path) return NULL;

    Image* image = (Image*)malloc(sizeof(Image));
    if (!image) return NULL;

    image->rect = rect;
    image->user_data = user_data;
    image->path = strdup(path);
    image->texture = NULL;

    // Detect if this is an SVG file
    bool is_svg = false;
    const char* dot = strrchr(path, '.');
    if (dot && SDL_strcasecmp(dot, ".svg") == 0) {
        is_svg = true;
    }

    // "Smart SVG" Loading: Rasterize at the correct physical size for the display
    if (is_svg && (rect.w > 0 || rect.h > 0)) {
        float scaleX = 1.0f, scaleY = 1.0f;
        SDL_GetRenderScale(renderer, &scaleX, &scaleY);

        // Calculate the physical pixels we need for the target size
        int targetW = (int)(rect.w * scaleX);
        int targetH = (int)(rect.h * scaleY);

        SDL_IOStream* io = SDL_IOFromFile(path, "rb");
        if (io) {
            // Tell SDL3_image exactly how large to rasterize the vector data
            SDL_Surface* surface = IMG_LoadSizedSVG_IO(io, targetW, targetH);
            SDL_CloseIO(io);

            if (surface) {
                image->texture = SDL_CreateTextureFromSurface(renderer, surface);
                SDL_DestroySurface(surface);
            }
        }
    }

    // Fallback: Use standard loader for non-SVGs or if sized loading failed
    if (!image->texture) {
        image->texture = IMG_LoadTexture(renderer, path);
    }

    if (!image->texture) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to load image at %s: %s", path, SDL_GetError());
    }

    return image;
}

Image* create_default_image(SDL_Renderer* renderer) {
    SDL_FRect default_rect = { 100, 20, 100, 100 };
    // You would need a real BMP at this path for this to work
    return create_image(renderer, default_rect, "assets/images/placeholder.bmp", NULL);
}

void destroy_image(Image* image) {
    if (!image) return;

    if (image->texture) {
        SDL_DestroyTexture(image->texture);
    }
    if (image->path) {
        free(image->path);
    }
    free(image);
}

void render_image(Image* image, SDL_Renderer* renderer) {
    if (!image || !renderer || !image->texture) return;

    // Get global scale to ensure High DPI consistency
    float scaleX = 1.0f, scaleY = 1.0f;
    SDL_GetRenderScale(renderer, &scaleX, &scaleY);

    float texW, texH;
    SDL_GetTextureSize(image->texture, &texW, &texH);

    SDL_FRect draw_rect = image->rect;
    
    // If rect has 0 width/height, use the native image size (scaled for DPI)
    if (draw_rect.w <= 0.0f) draw_rect.w = texW / scaleX;
    if (draw_rect.h <= 0.0f) draw_rect.h = texH / scaleY;

    SDL_RenderTexture(renderer, image->texture, NULL, &draw_rect);
}
