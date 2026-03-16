#define SDL_MAIN_HANDLED
#include "CoreView/examples/example_repo_A.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main(int argc, char* argv[]) {
    SDL_SetMainReady();
    exampleA_1();
    return 0;
}