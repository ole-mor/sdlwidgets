# CoreModel: Input State

Provides a snapshot of the current state of various input devices. This is *not* about event handling, but querying the instantaneous state.

| Object/Structure         | Associated Functions/Logic           | Description                                       | Use Case                                                                     |
| :----------------------- | :----------------------------------- | :------------------------------------------------ | :--------------------------------------------------------------------------- |
| `KeyboardState`          | `IsKeyPressed(scancode)`             | Represents the current state of all keys.         | Checking continuous key presses (e.g., movement) outside event loop.         |
|                          | `GetModifierState()`                 | Holds modifier states (Shift, Ctrl, Alt, etc.). | Checking modifier keys during actions.                                       |
| `MouseState`             | `GetMousePosition(window_relative)`  | Current mouse cursor position and button states.  | Getting cursor coordinates for UI interaction, checking held mouse buttons.  |
|                          | `IsMouseButtonPressed(button_mask)`  | Includes global and relative modes.               |                                                                              |
|                          | `GetRelativeMouseMovement()`         |                                                   |                                                                              |
| `GamepadState`           | `IsGamepadConnected(id)`             | State of a specific gamepad (axes, buttons, etc). | Reading joystick positions, button presses for game control or UI navigation. |
|                          | `GetGamepadAxisValue(id, axis)`      | Includes connection status, battery level.        |                                                                              |
|                          | `IsGamepadButtonPressed(id, button)` |                                                   |                                                                              |
|                          | `GetGamepadPowerInfo(id)`            |                                                   |                                                                              |
| `JoystickState`          | `IsJoystickConnected(id)`            | State of a generic joystick device.               | Similar to GamepadState, but for non-standard controllers.                   |
|                          | `GetJoystickAxisValue(id, axis)`     |                                                   |                                                                              |
|                          | `IsJoystickButtonPressed(id, button)`|                                                   |                                                                              |
|                          | `GetJoystickHatState(id, hat)`       |                                                   |                                                                              |
| `TouchState`             | `GetTouchDeviceCount()`              | Information about active touch points on devices. | Handling multi-touch gestures, touch-based UI interaction.                   |
|                          | `GetFingerInfo(touchID, index)`      | Includes finger position, pressure (if avail).    |                                                                              |

**SDL Interface:** Uses `SDL_GetKeyboardState`, `SDL_GetModState`, `SDL_GetMouseState`, `SDL_GetGlobalMouseState`, `SDL_GetRelativeMouseState`, `SDL_GetGamepads`, `SDL_GetGamepadAxis`, `SDL_GetGamepadButton`, `SDL_GetGamepadPowerInfo`, `SDL_GetJoysticks`, `SDL_GetJoystickAxis`, `SDL_GetJoystickButton`, `SDL_GetJoystickHat`, `SDL_GetTouchDevices`, `SDL_GetTouchFingers`.