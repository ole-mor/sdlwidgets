#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();

    SDL_Window* window = SDL_CreateWindow("SDL", 640, 480, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
    
    // --- TTF Setup ---
    // Load font (assuming font.ttf exists in the execution directory)
    TTF_Font* font = TTF_OpenFont("font.ttf", 24);
    SDL_Color white = {255, 255, 255, 255}; // Text color
    // Render text surface
    SDL_Surface* surfaceMessage = TTF_RenderText_Solid(font, "hello_world", 16, white);
    // Create texture from surface
    SDL_Texture* messageTexture = SDL_CreateTextureFromSurface(renderer, surfaceMessage);
    // Get texture dimensions for positioning
    SDL_Rect messageRect;
    messageRect.x = 10;  // X position
    messageRect.y = 10;  // Y position
    messageRect.w = surfaceMessage->w;
    messageRect.h = surfaceMessage->h;
    SDL_DestroySurface(surfaceMessage); // Free the surface, we only need the texture
    // --- End TTF Setup ---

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

        SDL_RenderTexture(renderer, messageTexture, NULL, &messageRect); // Draw the text texture


        SDL_RenderPresent(renderer);
        SDL_Delay(100);
    }

    SDL_DestroyTexture(messageTexture);
    TTF_CloseFont(font);


    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit(); // Quit SDL_ttf

    SDL_Quit();
    return 0;
}
