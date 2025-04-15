#include "components/button.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_log.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string.h>
#include <stdio.h>


int get_primary_screen_size(int* width, int* height) {
    SDL_DisplayID displayID = SDL_GetPrimaryDisplay();
    if (displayID == 0) { // Error check: SDL_GetPrimaryDisplay returns 0 on error
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Could not get primary display ID: %s", SDL_GetError());
        return -1; // Indicate error
    }

    // Get the current display mode
    const SDL_DisplayMode *displayMode = SDL_GetCurrentDisplayMode(displayID);
    // Or: const SDL_DisplayMode *displayMode = SDL_GetDesktopDisplayMode(displayID);

    if (!displayMode) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Could not get display mode for display %u: %s", displayID, SDL_GetError());
        return -1; // Indicate error
    }

    // Extract width and height
    if (width) *width = displayMode->w;
    if (height) *height = displayMode->h;

    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Primary display (%u) size: %d x %d", displayID, displayMode->w, displayMode->h);
    return 0; // Indicate success
}

void set_screen_to_top_corner(SDL_Window* window) {
    int width = 640;

    int screen_width, screen_height;
    if (get_primary_screen_size(&screen_width, &screen_height) == 0) {
        SDL_Log("Screenwidth: %d, Screenheight: %d", screen_width, screen_height);
    }

    int desired_x_of_rendered_window = screen_width - width - 1; // Window has 1 in padding
    int desired_y_of_rendered_window = 38; // Window "nav on windows has h="

    SDL_SetWindowPosition(window, desired_x_of_rendered_window, desired_y_of_rendered_window);
}

int main(int argc, char* argv[]) {

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD);
    TTF_Init();

    SDL_Window* window = SDL_CreateWindow("SDL", 640, 480, SDL_WINDOW_RESIZABLE);
    set_screen_to_top_corner(window);

    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);

    Button* button = create_default_button(renderer);

/*     const char* hw_text = "hello_world tis is awesome omg .";
    TTF_Font* font = TTF_OpenFont("assets/fonts/Assistant-Regular.ttf", 16);

    while (!font) {
        font = TTF_OpenFont("assets/fonts/Assistant-Regular.ttf", 16);
        if (font) {
            break;
        }
        SDL_Delay(5);
    }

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
 */

    int running = 1; 
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = 0;
            }

            handle_event_button(button, &event);
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 100, 101);
        SDL_RenderClear(renderer);

        render_button(button, renderer);

/*         SDL_RenderTexture(renderer, messageTexture, NULL, &messageRect);
 */
       

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }


/*     if (messageTexture && messageRect.w > 0 && messageRect.h > 0) {
        SDL_RenderTexture(renderer, messageTexture, NULL, &messageRect);
    }

    if (messageTexture) { // Check if texture exists before destroying
        SDL_DestroyTexture(messageTexture);
    }
    if (font) { // Check if font exists before closing <<<--- ADD THIS
        TTF_CloseFont(font);
    } */

    destroy_button(button);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit(); // Quit SDL_ttf

    SDL_Quit();
    return 0;
}
