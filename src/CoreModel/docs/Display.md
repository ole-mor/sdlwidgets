# CoreModel: Display Information

Represents the state and properties of connected display devices.

| Object/Structure         | Associated Functions/Logic           | Description                                      | Use Case                                                                   |
| :----------------------- | :----------------------------------- | :----------------------------------------------- | :------------------------------------------------------------------------- |
| `DisplayInfo`            | `GetDisplayID()`                     | Holds data about a single display.               | Positioning windows correctly, selecting optimal display modes, UI scaling. |
|                          | `GetDisplayName()`                   | Contains ID, name, bounds (total & usable),  |                                                                            |
|                          | `GetDisplayBounds()`                 | orientation, content scale, available modes.   |                                                                            |
|                          | `GetDisplayUsableBounds()`           | Properties ID for custom data.                 |                                                                            |
|                          | `GetDisplayOrientation()`            |                                                  |                                                                            |
|                          | `GetDisplayContentScale()`           |                                                  |                                                                            |
|                          | `GetFullscreenModes()`               |                                                  |                                                                            |
|                          | `GetDisplayProperties()`             |                                                  |                                                                            |
| `DisplayCollection`      | `GetDisplayCount()`                  | Manages the list of currently connected displays.| Determining primary display, iterating available displays.                 |
|                          | `GetDisplayInfoByIndex(index)`       |                                                  |                                                                            |
|                          | `GetDisplayInfoByID(id)`             |                                                  |                                                                            |
|                          | `GetPrimaryDisplayInfo()`            |                                                  |                                                                            |
|                          | `FindDisplayForPoint(point)`         |                                                  |                                                                            |
|                          | `FindDisplayForRect(rect)`           |                                                  |                                                                            |

**SDL Interface:** Uses `SDL_GetDisplays`, `SDL_GetPrimaryDisplay`, `SDL_GetDisplayProperties`, `SDL_GetDisplayName`, `SDL_GetDisplayBounds`, `SDL_GetDisplayUsableBounds`, `SDL_GetNaturalDisplayOrientation`, `SDL_GetCurrentDisplayOrientation`, `SDL_GetDisplayContentScale`, `SDL_GetFullscreenDisplayModes`, `SDL_GetDisplayForPoint`, `SDL_GetDisplayForRect`.