#ifndef APPLICATION_STATE_H
#define APPLICATION_STATE_H

#include <SDL3/SDL.h>
#include <SDL3/SDL_stdinc.h>

typedef enum {
    APP_STATE_INIT,
    APP_STATE_RUNNING,
    APP_STATE_PAUSED,
    APP_STATE_QUITTING
} AppState;

void SetAppState(AppState newState);

AppState GetAppState(void);

bool AppStateIsSubSystemInitialized(Uint32 subsystem_flags);

#endif