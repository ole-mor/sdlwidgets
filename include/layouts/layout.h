#ifndef LAYOUT_H
#define LAYOUT_H

#include <SDL3/SDL.h>
#include <stdbool.h>

typedef enum {
    LAYOUT_TYPE_BLOCK,
    LAYOUT_TYPE_V_STACK
} LayoutType;

typedef enum {
    SIZE_MODE_PIXELS,
    SIZE_MODE_PERCENT,
    SIZE_MODE_AUTO
} SizeMode;

typedef struct {
    SizeMode mode;
    float value;
} SizeProperty;

typedef struct LayoutNode {
    LayoutType type;
    const char* id;
    SDL_FRect calculated_bounds;
    SDL_FPoint calculated_content_offset; // e.g., top-left after padding

    SizeProperty requested_width;
    SizeProperty requested_height;
    float padding[4]; // Top, Right, Bottom, Left

    struct LayoutNode** children;
    int child_count;
    int child_capacity;

} LayoutNode;


LayoutNode* layout_node_create(LayoutType type, const char* id);
void layout_node_destroy_tree(LayoutNode* node);
void layout_node_add_child(LayoutNode* parent, LayoutNode* child);
void layout_node_set_size(LayoutNode* node, SizeProperty width, SizeProperty height);
void layout_node_set_padding(LayoutNode* node, float top, float right, float bottom, float left);
void layout_node_update_tree(LayoutNode* node, SDL_FRect parent_bounds);
const LayoutNode* layout_node_find_by_id(const LayoutNode* node, const char* id);


#endif // LAYOUT_H