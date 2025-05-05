#include "CoreView/examples/example_repo_A.h"
#include "CoreView/components/button.h"
#include "CoreView/components/text_label.h"
#include "CoreModel/application_state.h"

#include "utils/cJSON/cJSON_utils.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_log.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string.h>
#include <stdio.h>


int SDL_main(int argc, char* argv[]) {

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD) < 0) {
        SetAppState(APP_STATE_QUITTING);
    } else {
        if (!AppStateIsSubSystemInitialized(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
             SetAppState(APP_STATE_QUITTING);
        } else {
             if (TTF_Init() < 0) {
                 SetAppState(APP_STATE_QUITTING);
             } else {
                 SetAppState(APP_STATE_RUNNING);
             }
        }
    }

    SDL_Event event;
    while (GetAppState() != APP_STATE_QUITTING) {

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                SetAppState(APP_STATE_QUITTING);
            }
        }

        if (GetAppState() == APP_STATE_RUNNING) {
        }
    }

    if (TTF_WasInit()) {
        TTF_Quit();
    }
    SDL_Quit();

    return 0;
}