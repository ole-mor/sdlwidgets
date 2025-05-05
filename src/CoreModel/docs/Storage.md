# CoreModel: Storage Access

Provides an interface for reading/writing persistent data (e.g., save files, preferences).

| Object/Structure   | Associated Functions/Logic                   | Description                                        | Use Case                                                                       |
| :----------------- | :------------------------------------------- | :------------------------------------------------- | :----------------------------------------------------------------------------- |
| `StorageAccess`    | `GetPreferencePath(org, app)`                | Provides paths and operations for file I/O.        | Saving/loading game state, user preferences, configuration files.              |
|                    | `GetUserFolderPath(folder_enum)`             | Could abstract SDL_Storage or direct file access.| Accessing application-specific data directories.                               |
|                    | `ReadFile(path, &data, &size)`               |                                                    |                                                                                |
|                    | `WriteFile(path, data, size)`                |                                                    |                                                                                |
|                    | `LoadDataStructure(path, &struct)` (Helper)  |                                                    |                                                                                |
|                    | `SaveDataStructure(path, &struct)` (Helper)  |                                                    |                                                                                |
|                    | `DirectoryExists(path)`                      |                                                    |                                                                                |
|                    | `CreateDirectory(path)`                      |                                                    |                                                                                |
|                    | `ListDirectory(path)`                        |                                                    |                                                                                |

**SDL Interface:** Uses `SDL_GetPrefPath`, `SDL_GetUserFolder`, `SDL_LoadFile`, `SDL_SaveFile`, `SDL_CreateDirectory`, `SDL_EnumerateDirectory`, `SDL_GetPathInfo`, potentially `SDL_Storage` functions if using that abstraction layer.