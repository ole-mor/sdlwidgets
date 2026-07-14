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
    image->animation_data = NULL;
    image->texture = NULL;

    // Detect if this is an SVG file
    bool is_svg = false;
    bool is_gif = false;

    const char* dot = strrchr(path, '.');
    if (dot) { 
        if (SDL_strcasecmp(dot, ".svg") == 0) {
            is_svg = true;
        } else if (SDL_strcasecmp(dot, ".gif") == 0 ) {
            is_gif = true;
        } 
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

    if (is_gif) {
        IMG_Animation* anim = IMG_LoadAnimation(path);
        if (anim) {
            ImageAnimation* anim_data = (ImageAnimation*)malloc(sizeof(ImageAnimation));
            anim_data->animation = anim;
            anim_data->frame_count = anim->count;
            anim_data->current_frame = 0;
            anim_data->last_frame_time = SDL_GetTicks();
            
            // Allocate an array of texture pointers to hold all the frames
            anim_data->frames = (SDL_Texture**)malloc(sizeof(SDL_Texture*) * anim->count);
            
            for (int i = 0; i < anim->count; i++) {
                anim_data->frames[i] = SDL_CreateTextureFromSurface(renderer, anim->frames[i]);
            }
            
            image->animation_data = anim_data;
            
            // Point the main texture to the first frame so it has a valid default
            if (anim->count > 0) {
                image->texture = anim_data->frames[0];
            }
        }

    }

    // Fallback: Use standard loader for non-SVGs or if sized loading failed
    if (!image->texture) {
        image->texture = IMG_LoadTexture(renderer, path);
        if (!image->texture) {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to load image at %s %s", path, SDL_GetError());
        }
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

    if (image->animation_data) {
        for (int i = 0; i < image->animation_data->frame_count; i++) {
            if (image->animation_data->frames[i]) {
                SDL_DestroyTexture(image->animation_data->frames[i]);
            }
        }
        free(image->animation_data->frames);
        IMG_FreeAnimation(image->animation_data->animation);
        free(image->animation_data);
        
        // Prevent the standard cleanup from double-freeing our frame texture
        image->texture = NULL; 
    }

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

    if (image->animation_data) {
        ImageAnimation* anim = image->animation_data;
        Uint64 now = SDL_GetTicks();
        int delay = anim->animation->delays[anim->current_frame];

        if (delay <= 0) { delay = 100; }
        if (now - anim->last_frame_time >= delay) { 
            anim->current_frame = (anim->current_frame + 1 ) % anim->frame_count;
            anim->last_frame_time = now;
            image->texture = anim->frames[anim->current_frame];
         }

    }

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
