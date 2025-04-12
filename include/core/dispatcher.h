#ifndef DISPATCHER_H
#define DISPATCHER_H

#include "event.h"
#include <SDL3/SDL_events.h>
#include <stdbool.h>

struct AppContext;
struct Widget;

// Event handler callback type
typedef bool (*EventHandlerFunc)(struct Widget* widget, struct AppContext* context, const SDL_Event* event);
typedef void (*FrameworkEventHandlerFunc)(struct Widget* widget, struct AppContext* context, const FrameworkEvent* event);

// Dispatcher initialization and cleanup
void dispatcher_init(struct AppContext* context);
void dispatcher_cleanup(void);

// Event processing
void dispatcher_process_events(struct AppContext* context);

// Event registration
void dispatcher_register_handler(struct Widget* widget, EventHandlerFunc handler);
void dispatcher_register_framework_handler(struct Widget* widget, FrameworkEventHandlerFunc handler);

// Event dispatch helpers
void dispatcher_push_framework_event(const FrameworkEvent* event);
bool dispatcher_handle_sdl_event(struct AppContext* context, const SDL_Event* event);

#endif // DISPATCHER_H