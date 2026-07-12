#ifndef COREVIEW_NODE_H
#define COREVIEW_NODE_H

#include <SDL3/SDL.h>
#include <stdbool.h>

// Forward declarations to avoid cyclical includes
typedef struct Button Button;
typedef struct Image Image;
typedef struct TextLabel TextLabel;
typedef struct BoxModel BoxModel;
typedef struct FlexLayout FlexLayout;
typedef struct GridLayout GridLayout;

typedef enum {
    NODE_BUTTON,
    NODE_IMAGE,
    NODE_TEXT,
    NODE_BOXMODEL,
    NODE_FLEX,
    NODE_GRID
} NodeType;

typedef struct ViewNode ViewNode;
struct ViewNode {
    SDL_FRect rect;
    NodeType type;
    void* component; // Pointer to the actual struct (Button*, FlexLayout*, etc)
    
    bool is_visible;

    ViewNode* parent;
    ViewNode** children;
    int child_count;
    int capacity;
};

// Creates a new node representing a UI element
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

#endif // COREVIEW_NODE_H
