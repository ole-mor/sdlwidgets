#include "CoreView/examples/example_repo_A.h"
#include "CoreView/components/button.h"
#include "CoreView/components/text_label.h"
#include "CoreModel/application.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_log.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string.h>
#include <stdio.h>

int SDL_main(int argc, char* argv[]) {
    // exampleA_1();
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_Log("SDL_Init Error: %s", SDL_GetError());
        return 1;
    }

    // Optionally load from SDL's store
    InitializeAppMetadataFromSDL();

    // Set metadata properties
    SetAppMetadataProperty("name", "My SDL3 App");
    SetAppMetadataProperty("version", "1.0.0");
    SetAppMetadataProperty("identifier", "com.example.sdl3app");

    // Get and log metadata properties
    SDL_Log("App Name: %s", GetAppMetadataProperty("name"));
    SDL_Log("App Version: %s", GetAppMetadataProperty("version"));
    SDL_Log("App Identifier: %s", GetAppMetadataProperty("identifier"));

    SDL_Quit();

    
    return 0;
}
