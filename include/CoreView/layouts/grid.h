#ifndef GRID_LAYOUT_H
#define GRID_LAYOUT_H

#include <SDL3/SDL.h>
#include "CoreView/node.h"

typedef struct GridLayout {
    int columns;           // Number of columns in the grid
    float gap_x;           // Horizontal spacing between items
    float gap_y;           // Vertical spacing between items
} GridLayout;

// Create a new Grid Layout. 
GridLayout* create_grid_layout(int columns, float gap_x, float gap_y);

// Recalculates the positions of all children based on the layout rules
void grid_layout_update(struct ViewNode* grid_node);

// Free memory
void destroy_grid_layout(GridLayout* grid);

#endif // GRID_LAYOUT_H
