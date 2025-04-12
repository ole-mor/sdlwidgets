#ifndef CALLBACKS_H
#define CALLBACKS_H

#include <stdbool.h>

struct AppContext;
struct Widget;

// Basic callback types
typedef void (*VoidCallback)(void* user_data);
typedef bool (*BoolCallback)(void* user_data);
typedef void (*WidgetCallback)(struct Widget* widget, void* user_data);

// Event-specific callbacks
typedef void (*ClickCallback)(struct Widget* widget, void* user_data);
typedef void (*StateChangeCallback)(struct Widget* widget, void* old_state, void* new_state, void* user_data);
typedef void (*ScrollCallback)(struct Widget* widget, float delta_x, float delta_y, void* user_data);

// Command Pattern implementation
typedef struct Command {
    void (*execute)(struct AppContext* context, void* command_data);
    void (*undo)(struct AppContext* context, void* command_data);  // Optional
    void* command_data;
    bool can_undo;
} Command;

// Command creation and management
Command* command_create(
    void (*execute)(struct AppContext*, void*),
    void (*undo)(struct AppContext*, void*),
    void* command_data
);
void command_destroy(Command* command);
void command_execute(Command* command, struct AppContext* context);
bool command_can_undo(const Command* command);
void command_undo(Command* command, struct AppContext* context);

#endif // CALLBACKS_H