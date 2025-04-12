#ifndef WIDGET_BASE_H
#define WIDGET_BASE_H

#include <SDL3/SDL.h>
#include <stdbool.h>

// Forward declarations
struct AppContext;
struct LayoutNode;
struct Widget;

// Function pointer types for widget behaviors (Strategy Pattern)
typedef void (*WidgetRenderFunc)(struct Widget* widget, struct AppContext* context, SDL_Renderer* renderer);
typedef bool (*WidgetHandleEventFunc)(struct Widget* widget, struct AppContext* context, const SDL_Event* event);
typedef void (*WidgetUpdateFunc)(struct Widget* widget, struct AppContext* context, float deltaTime);
typedef void (*WidgetDestroyFunc)(struct Widget* widget);

// Common properties for all widgets (Composite Pattern: Component)
typedef struct Widget {
    SDL_FRect rect;              // Position and size relative to parent
    SDL_FRect computed_rect;     // Absolute position and size after layout
    bool visible;
    bool enabled;
    void* user_data;            // Widget-specific data

    // Widget implementation functions
    WidgetRenderFunc render;
    WidgetHandleEventFunc handle_event;
    WidgetUpdateFunc update;
    WidgetDestroyFunc destroy;

    // Hierarchy (Composite Pattern)
    struct Widget* parent;
    struct Widget** children;
    int child_count;
    int child_capacity;

    // Layout related data
    struct LayoutNode* layout_node;
} Widget;

// Base widget functions
Widget* widget_create(float x, float y, float w, float h);
void widget_destroy(Widget* widget);
void widget_add_child(Widget* parent, Widget* child);
void widget_remove_child(Widget* parent, Widget* child);

// Rendering and event handling
void widget_render(Widget* widget, struct AppContext* context, SDL_Renderer* renderer);
bool widget_handle_event(Widget* widget, struct AppContext* context, const SDL_Event* event);
void widget_render_recursive(Widget* widget, struct AppContext* context, SDL_Renderer* renderer);
bool widget_handle_event_recursive(Widget* widget, struct AppContext* context, const SDL_Event* event);

#endif // WIDGET_BASE_H