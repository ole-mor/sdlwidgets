#include "core/callbacks.h"
#include <stdlib.h>

Command* command_create(
    void (*execute)(struct AppContext*, void*),
    void (*undo)(struct AppContext*, void*),
    void* command_data)
{
    Command* cmd = (Command*)malloc(sizeof(Command));
    if (!cmd) return NULL;
    
    cmd->execute = execute;
    cmd->undo = undo;
    cmd->command_data = command_data;
    cmd->can_undo = undo != NULL;
    
    return cmd;
}

void command_destroy(Command* command) {
    if (!command) return;
    // Note: command_data cleanup is responsibility of the specific command implementation
    free(command);
}

void command_execute(Command* command, struct AppContext* context) {
    if (!command || !command->execute) return;
    command->execute(context, command->command_data);
}

bool command_can_undo(const Command* command) {
    return command && command->can_undo && command->undo != NULL;
}

void command_undo(Command* command, struct AppContext* context) {
    if (!command_can_undo(command)) return;
    command->undo(context, command->command_data);
}