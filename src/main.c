#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_log.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string.h>
#include <stdio.h>

int main(int argc, char* argv[]) {

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD);
    TTF_Init();

    SDL_Window* window = SDL_CreateWindow("SDL", 640, 480, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);


    const char* hw_text = "hello_world";
    TTF_Font* font = TTF_OpenFont("assets/fonts/Assistant-Regular.ttf", 12);
    SDL_Color white = {255, 255, 255, 255};
    // !!! CRASH HAPPENS INSIDE THIS CALL !!!
    SDL_Surface* surfaceMessage = TTF_RenderText_Blended(font, hw_text, 0, white);
    // This next line won't be reached if it crashes
    SDL_Texture* messageTexture = SDL_CreateTextureFromSurface(renderer, surfaceMessage);

    SDL_FRect messageRect; // Use SDL_FRect for SDL3 rendering functions

    // Get the dimensions from the surface BEFORE destroying it
    messageRect.w = (float)surfaceMessage->w;
    messageRect.h = (float)surfaceMessage->h;

    // Now destroy the surface as it's no longer needed
    SDL_DestroySurface(surfaceMessage);

    // Set the position
    messageRect.x = 20.0f; // Position X
    messageRect.y = 20.0f; // Position Y


    int running = 1; 
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = 0;
            }
        }
        SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
        SDL_RenderClear(renderer);

        SDL_RenderTexture(renderer, messageTexture, NULL, &messageRect);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }
    if (messageTexture && messageRect.w > 0 && messageRect.h > 0) {
        SDL_RenderTexture(renderer, messageTexture, NULL, &messageRect);
    }

    if (messageTexture) { // Check if texture exists before destroying
        SDL_DestroyTexture(messageTexture);
   }
   if (font) { // Check if font exists before closing <<<--- ADD THIS
       TTF_CloseFont(font);
   }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit(); // Quit SDL_ttf

    SDL_Quit();
    return 0;
}
