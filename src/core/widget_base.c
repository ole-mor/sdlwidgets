#include "core/widget_base.h"
#include "core/application.h"
#include <stdlib.h>
#include <string.h>

// Default widget functions
static void default_render(Widget* widget, struct AppContext* context, SDL_Renderer* renderer) {
    // Base widget has no visual representation
    (void)widget; (void)context; (void)renderer;
}

static bool default_handle_event(Widget* widget, struct AppContext* context, const SDL_Event* event) {
    // Base widget doesn't handle events
    (void)widget; (void)context; (void)event;
    return false;
}

static void default_update(Widget* widget, struct AppContext* context, float deltaTime) {
    // Base widget has no update logic
    (void)widget; (void)context; (void)deltaTime;
}

static void default_destroy(Widget* widget) {
    if (!widget) return;
    
    // Free children array
    if (widget->children) {
        free(widget->children);
        widget->children = NULL;
    }
    
    // User data should be freed by specific widget implementations
    if (widget->user_data) {
        // widget->user_data is freed by specific widget destroy functions
        widget->user_data = NULL;
    }
}

Widget* widget_create(float x, float y, float w, float h) {
    Widget* widget = (Widget*)calloc(1, sizeof(Widget));
    if (!widget) return NULL;

    // Initialize basic properties
    widget->rect = (SDL_FRect){ x, y, w, h };
    widget->computed_rect = widget->rect;
    widget->visible = true;
    widget->enabled = true;
    
    // Initialize hierarchy
    widget->parent = NULL;
    widget->children = NULL;
    widget->child_count = 0;
    widget->child_capacity = 0;
    
    // Set default functions
    widget->render = default_render;
    widget->handle_event = default_handle_event;
    widget->update = default_update;
    widget->destroy = default_destroy;

    return widget;
}

void widget_destroy(Widget* widget) {
    if (!widget) return;

    // Destroy children first
    for (int i = widget->child_count - 1; i >= 0; --i) {
        widget_destroy(widget->children[i]);
    }

    // Call widget-specific destroy function
    if (widget->destroy) {
        widget->destroy(widget);
    }

    // Free the widget itself
    free(widget);
}

void widget_add_child(Widget* parent, Widget* child) {
    if (!parent || !child || child->parent) return;

    // Resize children array if needed
    if (parent->child_count >= parent->child_capacity) {
        int new_capacity = parent->child_capacity == 0 ? 4 : parent->child_capacity * 2;
        Widget** new_children = (Widget**)realloc(parent->children, new_capacity * sizeof(Widget*));
        if (!new_children) return;
        
        parent->children = new_children;
        parent->child_capacity = new_capacity;
    }

    // Add child
    parent->children[parent->child_count++] = child;
    child->parent = parent;
}

void widget_remove_child(Widget* parent, Widget* child) {
    if (!parent || !child || child->parent != parent) return;

    // Find and remove child
    for (int i = 0; i < parent->child_count; i++) {
        if (parent->children[i] == child) {
            // Move remaining children
            memmove(&parent->children[i], 
                    &parent->children[i + 1], 
                    (parent->child_count - i - 1) * sizeof(Widget*));
            parent->child_count--;
            child->parent = NULL;
            break;
        }
    }
}

void widget_render_recursive(Widget* widget, struct AppContext* context, SDL_Renderer* renderer) {
    if (!widget || !widget->visible) return;

    // Render this widget
    if (widget->render) {
        widget->render(widget, context, renderer);
    }

    // Render children
    for (int i = 0; i < widget->child_count; i++) {
        widget_render_recursive(widget->children[i], context, renderer);
    }
}

// Export public widget rendering function
void widget_render(Widget* widget, struct AppContext* context, SDL_Renderer* renderer) {
    if (!widget || !widget->visible || !widget->render) return;
    widget->render(widget, context, renderer);
}

bool widget_handle_event_recursive(Widget* widget, struct AppContext* context, const SDL_Event* event) {
    if (!widget || !widget->visible || !widget->enabled) return false;

    // Handle children events first (in reverse order for proper z-index)
    for (int i = widget->child_count - 1; i >= 0; i--) {
        if (widget_handle_event_recursive(widget->children[i], context, event)) {
            return true;
        }
    }

    // Handle this widget's events
    if (widget->handle_event) {
        return widget->handle_event(widget, context, event);
    }

    return false;
}

// Export public event handling function
bool widget_handle_event(Widget* widget, struct AppContext* context, const SDL_Event* event) {
    if (!widget || !widget->visible || !widget->enabled || !widget->handle_event) return false;
    return widget->handle_event(widget, context, event);
}