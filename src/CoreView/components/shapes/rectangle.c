#include "CoreView/components/shapes/rectangle.h"

#include <SDL3/SDL.h>
#include <stdlib.h>

Rectangle* create_rectangle(
    SDL_Renderer* renderer,
    SDL_FRect rect,
    SDL_Color bg_color
) {

    /* Usage:

    SDL_FRect rect = { 10, 10, 200, 100 };
    SDL_Color bg_color = { 111, 111, 111, 255 };
    Rectangle* rectangle = create_rectangle(renderer, rect, bg_color);

    */

    Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
    if (!rectangle) return NULL;

    rectangle->rect = rect;
    rectangle->bg_color = bg_color;

    return rectangle;
}

Rectangle* create_default_rectangle(SDL_Renderer* renderer) {
    /* Usage:

    Rectangle* rectangle = create_default_rectangle(renderer);

    */

    SDL_FRect rect = { 10, 10, 200, 100 };
    SDL_Color bg_color = { 111, 111, 111, 255 };

    return create_rectangle(renderer, rect, bg_color);
}

void destroy_rectangle(Rectangle* rectangle) {
    if (rectangle) {
        free(rectangle);
    }
}

void render_rectangle(SDL_Renderer* renderer, Rectangle* rectangle) {
    if (!renderer || !rectangle) return;

    SDL_SetRenderDrawColor(
        renderer,
        rectangle->bg_color.r,
        rectangle->bg_color.g,
        rectangle->bg_color.b,
        rectangle->bg_color.a
    );
    SDL_RenderFillRect(renderer, &rectangle->rect);
}
