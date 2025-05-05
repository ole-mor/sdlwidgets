#include <SDL3/SDL.h>

int get_primary_screen_size(int* width, int* height) {
    SDL_DisplayID displayID = SDL_GetPrimaryDisplay();
    if (displayID == 0) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Could not get primary display ID: %s", SDL_GetError());
        return -1;
    }

    const SDL_DisplayMode *displayMode = SDL_GetCurrentDisplayMode(displayID);

    if (!displayMode) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Could not get display mode for display %u: %s", displayID, SDL_GetError());
        return -1;
    }

    if (width) *width = displayMode->w;
    if (height) *height = displayMode->h;

    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Primary display (%u) size: %d x %d", displayID, displayMode->w, displayMode->h);
    return 0;
}

void set_screen_to_top_corner(SDL_Window* window) {
    int width = 640;

    int screen_width, screen_height;
    if (get_primary_screen_size(&screen_width, &screen_height) == 0) {
        SDL_Log("Screenwidth: %d, Screenheight: %d", screen_width, screen_height);
    }

    int desired_x_of_rendered_window = screen_width - width - 1;
    int desired_y_of_rendered_window = 38;

    SDL_SetWindowPosition(window, desired_x_of_rendered_window, desired_y_of_rendered_window);
}
