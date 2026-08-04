#include "CoreView/node.h"
#include "CoreView/layouts/flex.h"
#include "CoreView/layouts/grid.h"
#include "CoreView/layouts/models/boxmodel.h"
#include "CoreView/components/button.h"
#include "CoreView/components/checkbox.h"
#include "CoreView/components/image.h"
#include "CoreView/components/text.h"
#include <stdlib.h>

ViewNode* create_node_ext(NodeType type, void* component, SDL_FRect initial_rect, SizeMode width_mode, SizeMode height_mode) {
    ViewNode* node = (ViewNode*)malloc(sizeof(ViewNode));
    if (!node) return NULL;
    
    node->type = type;
    node->component = component;
    node->rect = initial_rect;
    node->width_mode = width_mode;
    node->height_mode = height_mode;
    node->is_visible = true;
    node->style = (NodeStyle){0}; // default: no rounding, flat
    node->parent = NULL;
    node->child_count = 0;
    node->capacity = 4;
    node->children = (ViewNode**)malloc(sizeof(ViewNode*) * node->capacity);
    
    return node;
}

ViewNode* create_node(NodeType type, void* component, SDL_FRect initial_rect) {
    // Determine default sizing based on initial_rect
    // If rect is 0, default to HUG, else FIXED to maintain backwards compatibility
    SizeMode w_mode = (initial_rect.w == 0.0f) ? SIZE_HUG : SIZE_FIXED;
    SizeMode h_mode = (initial_rect.h == 0.0f) ? SIZE_HUG : SIZE_FIXED;
    return create_node_ext(type, component, initial_rect, w_mode, h_mode);
}

void node_add_child(ViewNode* parent, ViewNode* child) {
    if (!parent || !child) return;
    
    if (parent->child_count >= parent->capacity) {
        parent->capacity *= 2;
        parent->children = (ViewNode**)realloc(parent->children, sizeof(ViewNode*) * parent->capacity);
    }
    
    parent->children[parent->child_count++] = child;
    child->parent = parent;
}

void layout_tree(ViewNode* node) {
    if (!node || !node->is_visible) return;
    
    // Bottom-up pass: Layout children first so their sizes bubble up
    for (int i = 0; i < node->child_count; i++) {
        layout_tree(node->children[i]);
    }
    
    // Layout this node based on children
    switch (node->type) {
        case NODE_FLEX:
            flex_layout_update(node);
            break;
            
        case NODE_GRID:
            grid_layout_update(node);
            break;
            
        case NODE_BOXMODEL: {
            BoxModel* box = (BoxModel*)node->component;
            if (node->child_count > 0 && node->rect.w == 0) {
                ViewNode* child = node->children[0];
                node->rect.w = child->rect.w + box->margin.left + box->margin.right + box->padding.left + box->padding.right + (box->border_width * 2);
                node->rect.h = child->rect.h + box->margin.top + box->margin.bottom + box->padding.top + box->padding.bottom + (box->border_width * 2);
            }
            break;
        }
        default: break;
    }
}

void sync_tree(ViewNode* node) {
    if (!node || !node->is_visible) return;
    
    // Top-down pass: push node->rect into component structs, then sync children
    switch (node->type) {
        case NODE_BOXMODEL: {
            BoxModel* box = (BoxModel*)node->component;
            boxmodel_set_outer_rect(box, node->rect);
            if (node->child_count > 0) {
                node->children[0]->rect = box->content_rect;
            }
            break;
        }
        case NODE_BUTTON:
            ((Button*)node->component)->rect = node->rect;
            break;
        case NODE_CHECKBOX:
            ((Checkbox*)node->component)->rect = node->rect;
            break;
        case NODE_IMAGE:
            ((Image*)node->component)->rect = node->rect;
            break;
        case NODE_TEXT:
            ((Text*)node->component)->rect = node->rect;
            break;
        default: break;
    }
    
    // Sync children
    for (int i = 0; i < node->child_count; i++) {
        sync_tree(node->children[i]);
    }
}

void render_tree(ViewNode* node, SDL_Renderer* renderer) {
    if (!node || !node->is_visible) return;
    
    // Some elements draw their background first (like BoxModel)
    if (node->type == NODE_BOXMODEL) {
        render_boxmodel((BoxModel*)node->component, renderer);
    }
    
    // Draw children
    for (int i = 0; i < node->child_count; i++) {
        render_tree(node->children[i], renderer);
    }
    
    // Draw foreground components
    switch (node->type) {
        case NODE_BUTTON:
            if (node->style.corner_radius > 0.0f)
                render_button_rounded(renderer, (Button*)node->component, node->style.corner_radius);
            else
                render_button(renderer, (Button*)node->component);
            break;
        case NODE_CHECKBOX:
            if (node->style.corner_radius > 0.0f)
                render_checkbox_rounded(renderer, (Checkbox*)node->component, node->style.corner_radius);
            else
                render_checkbox(renderer, (Checkbox*)node->component);
            break;
        case NODE_IMAGE:
            render_image((Image*)node->component, renderer);
            break;
        case NODE_TEXT:
            render_text((Text*)node->component, renderer);
            break;
        default:
            break;
    }
}

void destroy_tree(ViewNode* node) {
    if (!node) return;
    
    for (int i = 0; i < node->child_count; i++) {
        destroy_tree(node->children[i]);
    }
    
    if (node->children) free(node->children);
    free(node);
}

void handle_event_tree(ViewNode* node, SDL_Event* event) {
    if (!node || !node->is_visible) return;
    
    // Bottom-up pass for events (children handle them first, like a z-index / bubbling)
    for (int i = 0; i < node->child_count; i++) {
        handle_event_tree(node->children[i], event);
    }
    
    switch (node->type) {
        case NODE_BUTTON:
            handle_event_button((Button*)node->component, event);
            break;
        case NODE_CHECKBOX:
            handle_event_checkbox((Checkbox*)node->component, event);
            break;
        case NODE_TEXT:
            handle_event_text((Text*)node->component, event);
            break;
        default:
            break;
    }
}
