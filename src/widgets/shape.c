#include "widgets/shape.h"
#include "core/application.h"
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846f

static void render_circle(SDL_Renderer* renderer, const SDL_FRect* bounds, const ShapeData* data) {
    // Calculate center and radius
    float cx = bounds->x + bounds->w / 2;
    float cy = bounds->y + bounds->h / 2;
    float radius = fminf(bounds->w, bounds->h) / 2;
    
    // Draw filled circle
    if (data->filled) {
        SDL_SetRenderDrawColor(renderer,
            data->fill_color.r,
            data->fill_color.g,
            data->fill_color.b,
            data->fill_color.a);

        // Use Bresenham's circle algorithm
        float x = radius;
        float y = 0;
        float err = 0;

        while (x >= y) {
            SDL_RenderLine(renderer, cx - x, cy + y, cx + x, cy + y);
            SDL_RenderLine(renderer, cx - x, cy - y, cx + x, cy - y);
            SDL_RenderLine(renderer, cx - y, cy + x, cx + y, cy + x);
            SDL_RenderLine(renderer, cx - y, cy - x, cx + y, cy - x);

            y += 1;
            err += 1 + 2 * y;
            if (2 * (err - x) + 1 > 0) {
                x -= 1;
                err += 1 - 2 * x;
            }
        }
    }

    // Draw stroke
    if (data->stroke_width > 0) {
        SDL_SetRenderDrawColor(renderer,
            data->stroke_color.r,
            data->stroke_color.g,
            data->stroke_color.b,
            data->stroke_color.a);

        // Draw circle outline using segments
        const int segments = 32;
        float prev_x = cx + radius;
        float prev_y = cy;

        for (int i = 1; i <= segments; i++) {
            float angle = (2 * PI * i) / segments;
            float x = cx + radius * cosf(angle);
            float y = cy + radius * sinf(angle);
            SDL_RenderLine(renderer, prev_x, prev_y, x, y);
            prev_x = x;
            prev_y = y;
        }
    }
}

static void render_triangle(SDL_Renderer* renderer, const ShapeData* data) {
    if (data->point_count < 3) return;

    // Draw filled triangle
    if (data->filled) {
        SDL_SetRenderDrawColor(renderer,
            data->fill_color.r,
            data->fill_color.g,
            data->fill_color.b,
            data->fill_color.a);

        // Simple triangle fill using horizontal scanlines
        float miny = fminf(fminf(data->points[1], data->points[3]), data->points[5]);
        float maxy = fmaxf(fmaxf(data->points[1], data->points[3]), data->points[5]);

        for (float y = miny; y <= maxy; y++) {
            float intersections[3];
            int intersection_count = 0;

            // Find intersections with each edge
            for (int i = 0; i < 3; i++) {
                float x1 = data->points[i * 2];
                float y1 = data->points[i * 2 + 1];
                float x2 = data->points[((i + 1) % 3) * 2];
                float y2 = data->points[((i + 1) % 3) * 2 + 1];

                if ((y1 <= y && y2 > y) || (y2 <= y && y1 > y)) {
                    float x = x1 + (y - y1) * (x2 - x1) / (y2 - y1);
                    intersections[intersection_count++] = x;
                }
            }

            // Draw horizontal line between intersections
            if (intersection_count >= 2) {
                float x1 = fminf(intersections[0], intersections[1]);
                float x2 = fmaxf(intersections[0], intersections[1]);
                SDL_RenderLine(renderer, x1, y, x2, y);
            }
        }
    }

    // Draw stroke
    if (data->stroke_width > 0) {
        SDL_SetRenderDrawColor(renderer,
            data->stroke_color.r,
            data->stroke_color.g,
            data->stroke_color.b,
            data->stroke_color.a);

        // Draw triangle outline
        SDL_RenderLine(renderer, data->points[0], data->points[1], data->points[2], data->points[3]);
        SDL_RenderLine(renderer, data->points[2], data->points[3], data->points[4], data->points[5]);
        SDL_RenderLine(renderer, data->points[4], data->points[5], data->points[0], data->points[1]);
    }
}

static void shape_render(Widget* widget, struct AppContext* context, SDL_Renderer* renderer) {
    ShapeData* data = (ShapeData*)widget->user_data;
    if (!data) return;

    switch (data->type) {
        case SHAPE_RECTANGLE: {
            if (data->filled) {
                SDL_SetRenderDrawColor(renderer,
                    data->fill_color.r,
                    data->fill_color.g,
                    data->fill_color.b,
                    data->fill_color.a);
                SDL_RenderFillRect(renderer, &widget->computed_rect);
            }

            if (data->stroke_width > 0) {
                SDL_SetRenderDrawColor(renderer,
                    data->stroke_color.r,
                    data->stroke_color.g,
                    data->stroke_color.b,
                    data->stroke_color.a);
                SDL_RenderRect(renderer, &widget->computed_rect);
            }
            break;
        }

        case SHAPE_CIRCLE:
            render_circle(renderer, &widget->computed_rect, data);
            break;

        case SHAPE_TRIANGLE:
            render_triangle(renderer, data);
            break;

        case SHAPE_LINE:
            if (data->point_count >= 2) {
                SDL_SetRenderDrawColor(renderer,
                    data->stroke_color.r,
                    data->stroke_color.g,
                    data->stroke_color.b,
                    data->stroke_color.a);
                SDL_RenderLine(renderer, 
                    data->points[0], data->points[1],
                    data->points[2], data->points[3]);
            }
            break;
    }
}

static void shape_destroy(Widget* widget) {
    if (!widget) return;
    free(widget->user_data);
    widget->user_data = NULL;
}

Widget* shape_create(float x, float y, float w, float h, ShapeType type) {
    Widget* shape = widget_create(x, y, w, h);
    if (!shape) return NULL;

    ShapeData* data = (ShapeData*)calloc(1, sizeof(ShapeData));
    if (!data) {
        widget_destroy(shape);
        return NULL;
    }

    // Initialize shape data
    data->type = type;
    data->fill_color = (SDL_Color){255, 255, 255, 255};
    data->stroke_color = (SDL_Color){0, 0, 0, 255};
    data->stroke_width = 1;
    data->filled = true;
    data->point_count = 0;

    shape->user_data = data;
    shape->render = shape_render;
    shape->destroy = shape_destroy;

    // Set default points based on shape type
    shape_set_rect(shape, x, y, w, h);

    return shape;
}

void shape_set_type(Widget* shape, ShapeType type) {
    if (!shape || !shape->user_data) return;
    ((ShapeData*)shape->user_data)->type = type;
}

void shape_set_fill_color(Widget* shape, SDL_Color color) {
    if (!shape || !shape->user_data) return;
    ((ShapeData*)shape->user_data)->fill_color = color;
}

void shape_set_stroke_color(Widget* shape, SDL_Color color) {
    if (!shape || !shape->user_data) return;
    ((ShapeData*)shape->user_data)->stroke_color = color;
}

void shape_set_stroke_width(Widget* shape, float width) {
    if (!shape || !shape->user_data) return;
    ((ShapeData*)shape->user_data)->stroke_width = width;
}

void shape_set_filled(Widget* shape, bool filled) {
    if (!shape || !shape->user_data) return;
    ((ShapeData*)shape->user_data)->filled = filled;
}

void shape_set_points(Widget* shape, const float* points, int count) {
    if (!shape || !shape->user_data || !points || count > 4) return;
    
    ShapeData* data = (ShapeData*)shape->user_data;
    for (int i = 0; i < count * 2; i++) {
        data->points[i] = points[i];
    }
    data->point_count = count;
}

void shape_set_rect(Widget* shape, float x, float y, float w, float h) {
    if (!shape || !shape->user_data) return;
    
    float points[] = {
        x, y,           // Top-left
        x + w, y,       // Top-right
        x + w, y + h,   // Bottom-right
        x, y + h        // Bottom-left
    };
    shape_set_points(shape, points, 4);
}

void shape_set_circle(Widget* shape, float cx, float cy, float radius) {
    if (!shape || !shape->user_data) return;
    shape_set_rect(shape, cx - radius, cy - radius, radius * 2, radius * 2);
}

void shape_set_line(Widget* shape, float x1, float y1, float x2, float y2) {
    if (!shape || !shape->user_data) return;
    
    float points[] = {x1, y1, x2, y2};
    shape_set_points(shape, points, 2);
}

void shape_set_triangle(Widget* shape, float x1, float y1, float x2, float y2, float x3, float y3) {
    if (!shape || !shape->user_data) return;
    
    float points[] = {x1, y1, x2, y2, x3, y3};
    shape_set_points(shape, points, 3);
}
