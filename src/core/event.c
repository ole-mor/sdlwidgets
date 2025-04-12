#include "core/event.h"
#include <SDL3/SDL.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 64

// Internal event queue structure
typedef struct {
    FrameworkEvent events[MAX_EVENTS];
    int head;
    int tail;
    int count;
} EventQueue;

static EventQueue* g_event_queue = NULL;

void event_queue_init(void) {
    if (g_event_queue) return;
    
    g_event_queue = (EventQueue*)malloc(sizeof(EventQueue));
    if (g_event_queue) {
        g_event_queue->head = 0;
        g_event_queue->tail = 0;
        g_event_queue->count = 0;
    }
}

static void free_event_data(FrameworkEvent* event) {
    if (!event) return;
    
    // Free allocated strings
    if (event->target_id) {
        free(event->target_id);
        event->target_id = NULL;
    }
    
    // Note: event->data and event->source are managed by the event creator
}

void event_queue_push(const FrameworkEvent* event) {
    if (!g_event_queue || !event) return;
    
    if (g_event_queue->count >= MAX_EVENTS) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "Event queue full, dropping event");
        return;
    }
    
    // Copy event to queue
    FrameworkEvent* slot = &g_event_queue->events[g_event_queue->tail];
    *slot = *event;
    
    // Deep copy string data
    if (event->target_id) {
        slot->target_id = strdup(event->target_id);
    }
    
    g_event_queue->tail = (g_event_queue->tail + 1) % MAX_EVENTS;
    g_event_queue->count++;
}

int event_queue_poll(FrameworkEvent* event) {
    if (!g_event_queue || !event || g_event_queue->count == 0) {
        return 0;
    }
    
    // Copy event from queue
    *event = g_event_queue->events[g_event_queue->head];
    
    // Clear the queue slot
    memset(&g_event_queue->events[g_event_queue->head], 0, sizeof(FrameworkEvent));
    
    g_event_queue->head = (g_event_queue->head + 1) % MAX_EVENTS;
    g_event_queue->count--;
    
    return 1;
}

void event_queue_cleanup(void) {
    if (!g_event_queue) return;
    
    // Free any remaining events in the queue
    while (g_event_queue->count > 0) {
        FrameworkEvent event;
        event_queue_poll(&event);
        free_event_data(&event);
    }
    
    free(g_event_queue);
    g_event_queue = NULL;
}

// Event creation helpers
FrameworkEvent* create_navigation_event(const char* target_page_id) {
    FrameworkEvent* event = (FrameworkEvent*)malloc(sizeof(FrameworkEvent));
    if (!event) return NULL;
    
    event->type = FW_EVENT_NAVIGATE;
    event->source = NULL;
    event->data = NULL;
    event->target_id = target_page_id ? strdup(target_page_id) : NULL;
    
    return event;
}

FrameworkEvent* create_state_change_event(void* source, void* state_data) {
    FrameworkEvent* event = (FrameworkEvent*)malloc(sizeof(FrameworkEvent));
    if (!event) return NULL;
    
    event->type = FW_EVENT_STATE_CHANGE;
    event->source = source;
    event->data = state_data;
    event->target_id = NULL;
    
    return event;
}

FrameworkEvent* create_layout_update_event(void* source) {
    FrameworkEvent* event = (FrameworkEvent*)malloc(sizeof(FrameworkEvent));
    if (!event) return NULL;
    
    event->type = FW_EVENT_LAYOUT_UPDATE;
    event->source = source;
    event->data = NULL;
    event->target_id = NULL;
    
    return event;
}