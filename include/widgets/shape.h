#ifndef SHAPE_H
#define SHAPE_H

#include <SDL3\SDL.h>

typedef struct {
    SDL_FRect rect;
    SDL_Color color;
} Shape;

Shape shape_create(float x, float y, float w, float h, SDL_Color color);
void shape_render(Shape* shape, SDL_Renderer* renderer);
void shape_move(Shape* shape, float dx, float dy);

#endif