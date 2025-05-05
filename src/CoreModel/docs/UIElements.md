# CoreModel: UI Element Data Models

Defines the data and state for common UI widgets. These are framework-specific structures.

| Object/Structure      | Associated Functions/Logic                      | Description                                       | Use Case                                                                      |
| :-------------------- | :---------------------------------------------- | :------------------------------------------------ | :---------------------------------------------------------------------------- |
| `UIElementBase`       | `GetElementID()`                                | Base structure/properties common to all UI elements.| Providing a common interface for layout, identification, basic state.         |
| (Abstract)            | `GetElementType()`                              | ID, Type, Position (FRectData), IsVisible,        |                                                                               |
|                       | `GetElementPosition()`                          | IsEnabled, ParentID, ChildrenIDs, PropertiesID.   |                                                                               |
|                       | `SetElementVisibility(visible)`                 |                                                   |                                                                               |
|                       | `SetElementEnabled(enabled)`                    |                                                   |                                                                               |
|                       | `GetElementProperty(name)`                      |                                                   |                                                                               |
|                       | `SetElementProperty(name, value)`               |                                                   |                                                                               |
| `LabelData`           | *Inherits Base* | Represents a non-interactive text element.        | Displaying static text, information messages, titles.                         |
| (Extends Base)        | `GetText()`                                     | Text content, FontResourceID, TextColor (ColorData),|                                                                               |
|                       | `SetText(text)`                                 | Alignment.                                        |                                                                               |
|                       | `SetTextColor(color)`                           |                                                   |                                                                               |
| `ButtonData`          | *Inherits Base* | Represents a clickable button.                    | Triggering actions, confirmations, navigation.                                |
| (Extends Base)        | `GetText()`                                     | Text content, FontResourceID, NormalColor,        |                                                                               |
|                       | `SetText(text)`                                 | HoverColor, PressedColor, DisabledColor,          |                                                                               |
|                       | `GetButtonState()` (Normal, Hover, Pressed)     | IsPressed (bool).                                 |                                                                               |
|                       | `SetButtonState(state)`                         |                                                   |                                                                               |
| `ImageData`           | *Inherits Base* | Displays a static image.                          | Icons, backgrounds, decorative elements.                                      |
| (Extends Base)        | `GetImageResourceID()`                          | ImageResourceID, ColorMod (ColorData).            |                                                                               |
|                       | `SetImageResourceID(id)`                        |                                                   |                                                                               |
|                       | `SetColorMod(color)`                            |                                                   |                                                                               |
| `PanelData`           | *Inherits Base* | A container element for grouping other elements.  | Organizing layout, creating distinct UI sections, backgrounds for groups.     |
| (Extends Base)        | `GetBackgroundColor()`                          | BackgroundColor (ColorData), BorderColor (ColorData),|                                                                               |
|                       | `SetBackgroundColor(color)`                     | BorderThickness. Layout properties (e.g., flow).|                                                                               |
| `TextInputData`       | *Inherits Base* | An editable text input field.                     | User input for forms, search bars, chat.                                      |
| (Extends Base)        | `GetText()`                                     | Text content, FontResourceID, TextColor,          |                                                                               |
|                       | `SetText(text)`                                 | CursorPosition, IsFocused, MaxLength.             |                                                                               |
|                       | `GetCursorPosition()`                           |                                                   |                                                                               |
|                       | `SetFocus(focused)`                             |                                                   |                                                                               |
| ... *other elements* | (Checkbox, Slider, Scrollbar, ListBox etc.)     | ...                                               | ...                                                                           |

**SDL Interface:** Uses primitive types (Rects, Colors). Relies on `SDL_Properties` extensively for custom state/data. Interaction logic (responding to clicks/keys) is typically handled by the ViewModel, which reads data from these Model objects. Text input uses `SDL_StartTextInput`, `SDL_StopTextInput`, `SDL_SetTextInputArea` (likely managed by ViewModel/View).