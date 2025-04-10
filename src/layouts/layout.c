#include "layouts/layout.h"
#include <stdlib.h>
#include <string.h>
#include <SDL3/SDL_log.h>

LayoutNode* layout_node_create(LayoutType type, const char* id) {
    LayoutNode* node = malloc(sizeof(LayoutNode));
    if (!node) return NULL;
    memset(node, 0, sizeof(LayoutNode));
    node->type = type;
    node->id = id;
    node->requested_width.mode = SIZE_MODE_AUTO;
    node->requested_height.mode = SIZE_MODE_AUTO;
    return node;
}

void layout_node_destroy_tree(LayoutNode* node) {
    if (!node) return;
    for (int i = 0; i < node->child_count; ++i) {
        layout_node_destroy_tree(node->children[i]);
    }
    free(node->children);
    free(node);
}

void layout_node_add_child(LayoutNode* parent, LayoutNode* child) {
    if (!parent || !child) return;
    if (parent->child_count >= parent->child_capacity) {
        int new_capacity = parent->child_capacity == 0 ? 4 : parent->child_capacity * 2;
        LayoutNode** new_children = realloc(parent->children, new_capacity * sizeof(LayoutNode*));
        if (!new_children) {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to realloc children");
            return;
        }
        parent->children = new_children;
        parent->child_capacity = new_capacity;
    }
    parent->children[parent->child_count++] = child;
}

void layout_node_set_size(LayoutNode* node, SizeProperty width, SizeProperty height) {
    if (!node) return;
    node->requested_width = width;
    node->requested_height = height;
}
void layout_node_set_padding(LayoutNode* node, float top, float right, float bottom, float left) {
     if (!node) return;
     node->padding[0] = top;
     node->padding[1] = right;
     node->padding[2] = bottom;
     node->padding[3] = left;
}


void layout_node_update_tree(LayoutNode* node, SDL_FRect parent_bounds) {
    if (!node) return;

    node->calculated_bounds = parent_bounds;

    node->calculated_content_offset.x = node->calculated_bounds.x + node->padding[3]; // Add left padding
    node->calculated_content_offset.y = node->calculated_bounds.y + node->padding[0]; // Add top padding

    float content_width = node->calculated_bounds.w - node->padding[1] - node->padding[3];
    float content_height = node->calculated_bounds.h - node->padding[0] - node->padding[2];

    if (node->type == LAYOUT_TYPE_V_STACK) {
        float current_y = node->calculated_content_offset.y;
        float child_height = (node->child_count > 0) ? (content_height / node->child_count) : 0;
        for (int i = 0; i < node->child_count; ++i) {
             SDL_FRect child_bounds = {
                node->calculated_content_offset.x,
                current_y,
                content_width,
                child_height
             };
             layout_node_update_tree(node->children[i], child_bounds);
             current_y += child_height;
        }
    } else { // LAYOUT_TYPE_BLOCK (and others default to this for now)
         SDL_FRect content_bounds = {
            node->calculated_content_offset.x,
            node->calculated_content_offset.y,
            content_width,
            content_height
         };
        for (int i = 0; i < node->child_count; ++i) {
             layout_node_update_tree(node->children[i], content_bounds);
        }
    }
     SDL_LogVerbose(SDL_LOG_CATEGORY_APPLICATION, "Layout updated node '%s': {%.1f, %.1f, %.1f, %.1f}",
         node->id ? node->id : "(no id)",
         node->calculated_bounds.x, node->calculated_bounds.y, node->calculated_bounds.w, node->calculated_bounds.h);
}

const LayoutNode* layout_node_find_by_id(const LayoutNode* node, const char* id) {
    if (!node || !id) return NULL;
    if (node->id && strcmp(node->id, id) == 0) {
        return node;
    }
    for (int i = 0; i < node->child_count; ++i) {
        const LayoutNode* found = layout_node_find_by_id(node->children[i], id);
        if (found) return found;
    }
    return NULL;
}