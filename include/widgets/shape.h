#ifndef WIDGET_SHAPE_H
#define WIDGET_SHAPE_H

#include "../core/widget_base.h"
#include <SDL3/SDL_pixels.h>
#include <stdbool.h>

typedef enum {
    SHAPE_RECTANGLE,
    SHAPE_CIRCLE,
    SHAPE_TRIANGLE,
    SHAPE_LINE
} ShapeType;

typedef struct {
    ShapeType type;
    SDL_Color fill_color;
    SDL_Color stroke_color;
    float stroke_width;
    bool filled;
    float points[8];  // Up to 4 points (x,y pairs) for shape vertices
    int point_count;
} ShapeData;

// Create a Shape widget
Widget* shape_create(float x, float y, float w, float h, ShapeType type);

// Shape configuration
void shape_set_type(Widget* shape, ShapeType type);
void shape_set_fill_color(Widget* shape, SDL_Color color);
void shape_set_stroke_color(Widget* shape, SDL_Color color);
void shape_set_stroke_width(Widget* shape, float width);
void shape_set_filled(Widget* shape, bool filled);

// Shape-specific configuration
void shape_set_points(Widget* shape, const float* points, int count);
void shape_set_rect(Widget* shape, float x, float y, float w, float h);
void shape_set_circle(Widget* shape, float cx, float cy, float radius);
void shape_set_line(Widget* shape, float x1, float y1, float x2, float y2);
void shape_set_triangle(Widget* shape, float x1, float y1, float x2, float y2, float x3, float y3);

#endif // WIDGET_SHAPE_H