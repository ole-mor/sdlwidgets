#ifndef DEV_UTILS_H
#define DEV_UTILS_H

#include <SDL3/SDL.h>


int get_primary_screen_size(int* width, int* height);

void set_screen_to_top_corner(SDL_Window* window);

#endif