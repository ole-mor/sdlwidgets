# CoreModel: Application State

Manages global application-level information and state.

| Object/Structure          | Associated Functions/Logic                 | Description                                      | Use Case                                                                 |
| :------------------------ | :----------------------------------------- | :----------------------------------------------- | :----------------------------------------------------------------------- |
| `AppMetadata`             | `GetAppMetadataProperty(name)`             | Stores application name, version, identifier.    | Displaying app info (About dialog), logging, identifying storage paths.  |
|                           | `SetAppMetadataProperty(name, value)`      |                                                  |                                                                          |
| `AppState`                | `IsSubSystemInitialized(flag)`             | Tracks initialized SDL subsystems, app lifecycle | Checking if systems (Video, Audio) are ready, managing shutdown.         |
|                           | `SetAppState(state_enum)`                  | (e.g., Running, Paused, Quitting).             | Controlling main loop behavior.                                          |
| `EnvironmentData`         | `GetEnvironmentVariable(name)`             | Access to system environment variables.          | Reading configuration from environment, finding system paths.            |
|                           | `SetEnvironmentVariable(name, value, ovr)` |                                                  | Setting up environment for child processes (if any).                     |
| `GlobalProperties`        | `GetGlobalProperty(...)`                   | Access to SDL's global properties store.       | Storing/retrieving application-wide settings or flags via SDL properties. |
|                           | `SetGlobalProperty(...)`                   |                                                  |                                                                          |
| `AppConfig` (Custom)      | `LoadAppConfig(path)`                      | Holds application-specific settings loaded       | Managing user preferences, graphical settings, control bindings.         |
|                           | `SaveAppConfig(path)`                      | from a file or defaults.                       |                                                                          |
|                           | `GetConfigValue(key)`                      | (Could use SDL_Properties internally).         |                                                                          |
|                           | `SetConfigValue(key, value)`               |                                                  |                                                                          |

**SDL Interface:** Uses `SDL_GetAppMetadataProperty`, `SDL_SetAppMetadataProperty`, `SDL_WasInit`, `SDL_GetGlobalProperties`, `SDL_GetEnvironmentVariable`.


# USAGE

## Application metadata
```
int SDL_main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD);
    TTF_Init();

    LoadMetadataFromFile();
    
    const char* currentName = GetAppMetadataProperty("name");

    if (!currentName || currentName[0] == '\0') {
        SetAppMetadataProperty("name", "My SDL3 App");
        SetAppMetadataProperty("version", "1.0.2");
        SetAppMetadataProperty("identifier", "com.example.sdl3app");
        SaveMetadataToFile();
    }

    SDL_Log("App Name: %s", GetAppMetadataProperty("name"));
    SDL_Log("App Version: %s", GetAppMetadataProperty("version"));
    SDL_Log("App Identifier: %s", GetAppMetadataProperty("identifier"));

    SDL_Quit();
    return 0;
}
```

## Application state

```

```