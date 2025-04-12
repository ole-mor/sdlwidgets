#ifndef EVENT_H
#define EVENT_H

#include <SDL3/SDL_events.h>

// Framework-specific event types
typedef enum {
    FW_EVENT_NONE = 0,
    FW_EVENT_NAVIGATE,      // Navigation between pages
    FW_EVENT_STATE_CHANGE,  // Component state changes
    FW_EVENT_LAYOUT_UPDATE, // Layout recalculation needed
    FW_EVENT_ANIMATION_COMPLETE // Animation completion
} FrameworkEventType;

// Framework event data structure
typedef struct {
    FrameworkEventType type;
    void* source;          // Source widget/component
    void* data;           // Event-specific data
    char* target_id;      // Optional target identifier (e.g., page ID for navigation)
} FrameworkEvent;

// Event queue functions
void event_queue_init(void);
void event_queue_push(const FrameworkEvent* event);
int event_queue_poll(FrameworkEvent* event);
void event_queue_cleanup(void);

// Event creation helpers
FrameworkEvent* create_navigation_event(const char* target_page_id);
FrameworkEvent* create_state_change_event(void* source, void* state_data);
FrameworkEvent* create_layout_update_event(void* source);

#endif // EVENT_H