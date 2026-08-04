#ifndef COREVIEW_NODE_H
#define COREVIEW_NODE_H

#include <SDL3/SDL.h>
#include <stdbool.h>

// Forward declarations to avoid cyclical includes
typedef struct Button Button;
typedef struct Checkbox Checkbox;
typedef struct Image Image;
typedef struct Text Text;
typedef struct BoxModel BoxModel;
typedef struct FlexLayout FlexLayout;
typedef struct GridLayout GridLayout;

typedef enum {
    NODE_BUTTON,
    NODE_CHECKBOX,
    NODE_IMAGE,
    NODE_TEXT,
    NODE_BOXMODEL,
    NODE_FLEX,
    NODE_GRID
} NodeType;

typedef enum {
    SIZE_FIXED,
    SIZE_HUG,
    SIZE_FULL
} SizeMode;

// Visual style properties set by the caller — decouples appearance from component logic
typedef struct {
    float corner_radius; // 0.0f = sharp/flat, > 0.0f = rounded corners
} NodeStyle;

typedef struct ViewNode ViewNode;
struct ViewNode {
    SDL_FRect rect;
    NodeType type;
    void* component; // Pointer to the actual struct (Button*, FlexLayout*, etc)
    
    SizeMode width_mode;
    SizeMode height_mode;
    
    bool is_visible;

    NodeStyle style; // Visual style — set by the caller, read by render_tree

    ViewNode* parent;
    ViewNode** children;
    int child_count;
    int capacity;
};

// Creates a new node representing a UI element with sizing modes
ViewNode* create_node_ext(NodeType type, void* component, SDL_FRect initial_rect, SizeMode width_mode, SizeMode height_mode);

// Creates a new node representing a UI element with default SIZE_FIXED mode
ViewNode* create_node(NodeType type, void* component, SDL_FRect initial_rect);

// Adds a child node to a parent node
void node_add_child(ViewNode* parent, ViewNode* child);

// Triggers recursive layout calculations starting from this node downwards
void layout_tree(ViewNode* node);

// Synchronizes the calculated node->rect down into the inner component structs
void sync_tree(ViewNode* node);

// Triggers recursive rendering starting from this node downwards
void render_tree(ViewNode* node, SDL_Renderer* renderer);

// Destroys the node and all its children
void destroy_tree(ViewNode* node);

// Recursively processes events for the node tree
void handle_event_tree(ViewNode* node, SDL_Event* event);

#endif // COREVIEW_NODE_H
