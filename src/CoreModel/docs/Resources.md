# CoreModel: Resources

Manages loaded application assets like images, fonts, and audio clips.

| Object/Structure   | Associated Functions/Logic                   | Description                                        | Use Case                                                                  |
| :----------------- | :------------------------------------------- | :------------------------------------------------- | :------------------------------------------------------------------------ |
| `ImageResource`    | `LoadImage(path_or_id)`                      | Represents a loaded image/texture.                 | Storing image data for UI elements (icons, backgrounds), sprites.         |
|                    | `GetImageSize()`                             | Holds dimensions, format, possibly SDL_Texture* | Caching loaded assets to avoid redundant loads.                           |
|                    | `GetTextureID()` (if using renderer textures)| or SDL_Surface* pointer/ID, Properties ID.       |                                                                           |
|                    | `GetImageProperties()`                       |                                                    |                                                                           |
|                    | `UnloadImage(id)`                            |                                                    |                                                                           |
| `FontResource`     | `LoadFont(path_or_id, point_size)`           | Represents a loaded font file (e.g., TTF).         | Rendering text labels, buttons, other UI text.                            |
|                    | `GetFontID()`                                | Holds font metadata, maybe SDL_Font* pointer/ID.   | Caching fonts at specific sizes.                                          |
|                    | `GetFontProperties()`                        | (Requires SDL_ttf library typically)               |                                                                           |
|                    | `UnloadFont(id)`                             |                                                    |                                                                           |
| `AudioResource`    | `LoadAudioClip(path_or_id)`                  | Represents a loaded sound effect or music track.   | Playing UI feedback sounds, background music.                             |
|                    | `GetAudioSpec()`                             | Holds audio data (buffer, length, format),       | Caching loaded audio.                                                     |
|                    | `GetAudioBuffer()`                           | maybe SDL_AudioSpec, Properties ID.              |                                                                           |
|                    | `GetAudioProperties()`                       |                                                    |                                                                           |
|                    | `UnloadAudioClip(id)`                        |                                                    |                                                                           |
| `ResourceManager`  | `GetResource(type, id)`                      | Central registry/cache for all loaded resources. | Providing unified access to assets, managing loading/unloading lifetimes. |
|                    | `ReleaseResource(type, id)`                  |                                                    | Preventing memory leaks by tracking resource usage.                       |
|                    | `PreloadResources(list)`                     |                                                    | Loading assets during loading screens.                                    |

**SDL Interface:** Uses `SDL_LoadBMP` (or IMG/Texture functions), `SDL_CreateTextureFromSurface`, `SDL_DestroyTexture`, `SDL_LoadWAV`, `SDL_free`, `SDL_LoadFile`. Font loading typically requires the separate `SDL_ttf` library. Texture functions (`SDL_CreateTexture...`) are more relevant if the Model directly manages GPU resources, otherwise it might just hold `SDL_Surface` data.