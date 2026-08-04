#ifndef RECTANGLE_H
#define RECTANGLE_H

#include <SDL3/SDL.h>

typedef struct Rectangle Rectangle;

struct Rectangle {
    SDL_FRect rect;
    SDL_Color bg_color;
};

Rectangle* create_rectangle(
    SDL_Renderer* renderer,
    SDL_FRect rect,
    SDL_Color bg_color
);

Rectangle* create_default_rectangle(SDL_Renderer* renderer);

void destroy_rectangle(Rectangle* rectangle);

void render_rectangle(SDL_Renderer* renderer, Rectangle* rectangle);

#endif
