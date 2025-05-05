# CoreModel: Graphics Primitives

Defines fundamental data structures for graphical representation, independent of actual rendering.

| Object/Structure | Associated Functions/Logic                 | Description                                       | Use Case                                                                 |
| :--------------- | :----------------------------------------- | :------------------------------------------------ | :----------------------------------------------------------------------- |
| `ColorData`      | `CreateColor(r, g, b, a)`                  | Represents an RGBA color (typically float 0-1).   | Defining colors for UI elements, text, backgrounds, blend operations.    |
|                  | `LerpColor(c1, c2, t)`                     | Can store as SDL_Color (Uint8) if needed.       |                                                                          |
| `PointData`      | `CreatePoint(x, y)`                        | Represents an integer 2D coordinate.              | Defining specific pixel locations, corners of shapes.                    |
| `FPointData`     | `CreateFPoint(x, y)`                       | Represents a floating-point 2D coordinate.        | Defining sub-pixel positions, precise geometry.                          |
| `RectData`       | `CreateRect(x, y, w, h)`                   | Represents an integer rectangle (position+size).  | Defining UI element bounds, clipping areas, source/destination rectangles. |
|                  | `RectContainsPoint(rect, point)`           |                                                   |                                                                          |
|                  | `RectsIntersect(r1, r2)`                   |                                                   |                                                                          |
| `FRectData`      | `CreateFRect(x, y, w, h)`                  | Represents a float rectangle (position+size).     | Defining sub-pixel bounds, smooth scaling/positioning.                   |
|                  | `FRectContainsFPoint(frect, fpoint)`       |                                                   |                                                                          |
|                  | `FRectsIntersect(fr1, fr2)`                |                                                   |                                                                          |
| `Vector2D`       | `CreateVector(x, y)`                       | A 2D vector for position, direction, or scale.    | Physics calculations, layout offsets, transformations.                   |
|                  | `VectorAdd(v1, v2)`                        |                                                   |                                                                          |
|                  | `VectorSubtract(v1, v2)`                   |                                                   |                                                                          |
|                  | `VectorScale(v, scalar)`                   |                                                   |                                                                          |
|                  | `VectorNormalize(v)`                       |                                                   |                                                                          |
|                  | `VectorMagnitude(v)`                       |                                                   |                                                                          |

**SDL Interface:** Uses `SDL_Color`, `SDL_FColor`, `SDL_Point`, `SDL_FPoint`, `SDL_Rect`, `SDL_FRect` as underlying or convertible types. Uses rect functions like `SDL_PointInRect`, `SDL_HasRectIntersection`.