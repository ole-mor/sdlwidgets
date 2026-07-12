#include "CoreView/layouts/grid.h"
#include "CoreView/node.h"
#include <stdio.h>

int main() {
    GridLayout* grid = create_grid_layout(2, 10.0f, 10.0f);
    ViewNode* grid_node = create_node(NODE_GRID, grid, (SDL_FRect){0, 0, 100, 0});
    
    ViewNode* child1 = create_node(NODE_BUTTON, NULL, (SDL_FRect){0,0,20,20});
    ViewNode* child2 = create_node(NODE_BUTTON, NULL, (SDL_FRect){0,0,30,30});
    ViewNode* child3 = create_node(NODE_BUTTON, NULL, (SDL_FRect){0,0,40,40});
    
    node_add_child(grid_node, child1);
    node_add_child(grid_node, child2);
    node_add_child(grid_node, child3);
    
    layout_tree(grid_node);
    
    printf("Child 1: %f, %f, %f, %f\n", child1->rect.x, child1->rect.y, child1->rect.w, child1->rect.h);
    printf("Child 2: %f, %f, %f, %f\n", child2->rect.x, child2->rect.y, child2->rect.w, child2->rect.h);
    printf("Child 3: %f, %f, %f, %f\n", child3->rect.x, child3->rect.y, child3->rect.w, child3->rect.h);
    
    return 0;
}
