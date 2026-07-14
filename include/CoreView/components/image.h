#ifndef IMAGE_H
#define IMAGE_H

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

typedef struct ImageAnimation ImageAnimation;
struct ImageAnimation {
    IMG_Animation* animation;
    SDL_Texture** frames;
    int frame_count;
    int current_frame;
    Uint64 last_frame_time;
};

typedef struct Image Image; 

struct Image {
    SDL_FRect rect;
    char* path;
    SDL_Texture* texture;
    ImageAnimation* animation_data;
    void* user_data;
};

Image* create_image(
    SDL_Renderer* renderer,
    SDL_FRect rect,
    const char* path,
    void* user_data
);

Image* create_default_image(SDL_Renderer* renderer);

void destroy_image(Image* image);

void render_image(Image* image, SDL_Renderer* renderer);

#endif
