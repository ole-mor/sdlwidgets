#include "layouts/app_layout.h"
#include <SDL3/SDL_pixels.h> // For SDL_Color if needed

LayoutNode* create_app_layout_structure(AppContext* context) {

    LayoutNode* root = layout_node_create(LAYOUT_TYPE_V_STACK, "root");
    layout_node_set_padding(root, 10, 10, 10, 10); // Add some padding to the root

    LayoutNode* shape_area = layout_node_create(LAYOUT_TYPE_BLOCK, "shape_area");
    layout_node_set_padding(shape_area, 20, 20, 20, 20);

    LayoutNode* button_area = layout_node_create(LAYOUT_TYPE_BLOCK, "button_area");
    layout_node_set_padding(button_area, 20, 20, 20, 20); // More padding for button

    layout_node_add_child(root, shape_area);
    layout_node_add_child(root, button_area);

    int w, h;
    SDL_GetWindowSizeInPixels(context->window, &w, &h);
    SDL_FRect initial_bounds = { 0.0f, 0.0f, (float)w, (float)h };
    layout_node_update_tree(root, initial_bounds); // Perform initial calculation

    return root;
}