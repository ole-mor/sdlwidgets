#include "CoreModel/application_state.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_log.h>

static AppState g_currentAppState = APP_STATE_INIT;

void SetAppState(AppState newState) {
    if (g_currentAppState != newState) {
        SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION,
                    "Application state changing from %d to %d",
                    (int)g_currentAppState,
                    (int)newState);
        g_currentAppState = newState;
    } else {
        // SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION,
        //              "SetAppState called with the same state: %d", (int)newState);
    }
}

AppState GetAppState(void) {
    return g_currentAppState;
}

bool AppStateIsSubSystemInitialized(Uint32 subsystem_flags) {
    Uint32 all_initialized_flags = SDL_WasInit(0);
    Uint32 common_initialized_flags = all_initialized_flags & subsystem_flags;
    bool are_all_initialized = (common_initialized_flags == subsystem_flags);

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION,
                 "AppStateIsSubSystemInitialized Check: Request=0x%X, AllInitialized=0x%X, Common=0x%X, Result=%s",
                 subsystem_flags,
                 all_initialized_flags,
                 common_initialized_flags,
                 are_all_initialized ? "TRUE" : "FALSE");
    return are_all_initialized;
}