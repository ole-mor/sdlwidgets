#include "core/dispatcher.h"
#include "core/application.h"
#include "core/widget_base.h"
#include "app/page.h" // Added include for Page definition
#include <SDL3/SDL.h>
#include <stdlib.h>

#define MAX_HANDLERS 32

typedef struct {
    struct Widget* widget;
    EventHandlerFunc handler;
} EventHandler;

typedef struct {
    struct Widget* widget;
    FrameworkEventHandlerFunc handler;
} FrameworkEventHandler;

// Dispatcher state
static struct {
    EventHandler sdl_handlers[MAX_HANDLERS];
    int sdl_handler_count;
    
    FrameworkEventHandler framework_handlers[MAX_HANDLERS];
    int framework_handler_count;
    
    struct AppContext* context;
} dispatcher_state;

void dispatcher_init(struct AppContext* context) {
    dispatcher_state.sdl_handler_count = 0;
    dispatcher_state.framework_handler_count = 0;
    dispatcher_state.context = context;
    
    event_queue_init(); // Initialize the framework event queue
}

void dispatcher_cleanup(void) {
    dispatcher_state.sdl_handler_count = 0;
    dispatcher_state.framework_handler_count = 0;
    dispatcher_state.context = NULL;
    
    event_queue_cleanup();
}

void dispatcher_register_handler(struct Widget* widget, EventHandlerFunc handler) {
    if (!widget || !handler || dispatcher_state.sdl_handler_count >= MAX_HANDLERS) return;
    
    dispatcher_state.sdl_handlers[dispatcher_state.sdl_handler_count++] = (EventHandler){
        .widget = widget,
        .handler = handler
    };
}

void dispatcher_register_framework_handler(struct Widget* widget, FrameworkEventHandlerFunc handler) {
    if (!widget || !handler || dispatcher_state.framework_handler_count >= MAX_HANDLERS) return;
    
    dispatcher_state.framework_handlers[dispatcher_state.framework_handler_count++] = (FrameworkEventHandler){
        .widget = widget,
        .handler = handler
    };
}

bool dispatcher_handle_sdl_event(struct AppContext* context, const SDL_Event* event) {
    if (!context || !event) return false;

    // First, handle events through the widget tree
    if (context->current_page && context->current_page->root_widget) {
        if (widget_handle_event_recursive(context->current_page->root_widget, context, event)) {
            return true;
        }
    }

    // Then try registered handlers (for global event handling)
    for (int i = 0; i < dispatcher_state.sdl_handler_count; i++) {
        EventHandler* handler = &dispatcher_state.sdl_handlers[i];
        if (handler->handler(handler->widget, context, event)) {
            return true;
        }
    }

    return false;
}

static void handle_framework_events(struct AppContext* context) {
    FrameworkEvent event;
    
    while (event_queue_poll(&event)) {
        // Special handling for navigation events
        if (event.type == FW_EVENT_NAVIGATE && event.target_id) {
            // Handle page navigation here
            // This would typically involve the application changing pages
            continue;
        }
        
        // Handle layout update events
        if (event.type == FW_EVENT_LAYOUT_UPDATE && context->current_page) {
            // Trigger layout recalculation
            // This would typically involve updating the layout tree
            continue;
        }
        
        // Dispatch to registered framework event handlers
        for (int i = 0; i < dispatcher_state.framework_handler_count; i++) {
            FrameworkEventHandler* handler = &dispatcher_state.framework_handlers[i];
            handler->handler(handler->widget, context, &event);
        }
    }
}

void dispatcher_process_events(struct AppContext* context) {
    if (!context) return;

    SDL_Event sdl_event;
    while (SDL_PollEvent(&sdl_event)) {
        // Handle SDL quit events
        if (sdl_event.type == SDL_EVENT_QUIT) {
            context->is_running = false;
            continue;
        }
        
        // Handle window events
        if (sdl_event.type == SDL_EVENT_WINDOW_RESIZED) {
            // Update layout if window is resized
            if (context->current_page && context->current_page->root_widget) {
                SDL_FRect new_bounds = { 0, 0, 
                    (float)sdl_event.window.data1, 
                    (float)sdl_event.window.data2 };
                // Trigger layout update
                FrameworkEvent* layout_event = create_layout_update_event(context->current_page->root_widget);
                dispatcher_push_framework_event(layout_event);
                free(layout_event);
            }
        }

        // Dispatch SDL event through the system
        dispatcher_handle_sdl_event(context, &sdl_event);
    }

    // Handle framework events
    handle_framework_events(context);
}

void dispatcher_push_framework_event(const FrameworkEvent* event) {
    if (!event) return;
    event_queue_push(event);
}