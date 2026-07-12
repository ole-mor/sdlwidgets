#include "CoreView/layouts/grid.h"
#include <stdlib.h>

GridLayout* create_grid_layout(int columns, float gap_x, float gap_y) {
    GridLayout* grid = (GridLayout*)malloc(sizeof(GridLayout));
    if (!grid) return NULL;
    
    grid->columns = columns > 0 ? columns : 1;
    grid->gap_x = gap_x;
    grid->gap_y = gap_y;
    
    return grid;
}

void grid_layout_update(ViewNode* grid_node) {
    if (!grid_node || !grid_node->component || grid_node->child_count == 0) return;
    
    GridLayout* grid = (GridLayout*)grid_node->component;
    float col_w = 0.0f;
    
    // Determine column width
    if (grid_node->rect.w > 0) {
        float total_gap_w = (grid->columns - 1) * grid->gap_x;
        col_w = (grid_node->rect.w - total_gap_w) / grid->columns;
    } else {
        // Shrink-to-fit: Find the widest child
        for (int i = 0; i < grid_node->child_count; i++) {
            if (!grid_node->children[i]->is_visible) continue;
            if (grid_node->children[i]->rect.w > col_w) {
                col_w = grid_node->children[i]->rect.w;
            }
        }
    }
    
    float current_y = grid_node->rect.y;
    float max_row_h = 0.0f;
    
    int visible_col_index = 0;
    
    for (int i = 0; i < grid_node->child_count; i++) {
        ViewNode* child = grid_node->children[i];
        if (!child->is_visible) continue;
        
        int col_index = visible_col_index % grid->columns;
        
        // At the start of a new row, calculate the max height for this row
        if (col_index == 0) {
            max_row_h = 0.0f;
            int visible_items_ahead = 0;
            
            for (int j = i; j < grid_node->child_count; j++) {
                if (grid_node->children[j]->is_visible) {
                    if (grid_node->children[j]->rect.h > max_row_h) {
                        max_row_h = grid_node->children[j]->rect.h;
                    }
                    visible_items_ahead++;
                    if (visible_items_ahead >= grid->columns) break;
                }
            }
        }
        
        // Calculate X based on column index
        child->rect.x = grid_node->rect.x + col_index * (col_w + grid->gap_x);
        child->rect.y = current_y;
        
        // Optionally stretch the child to fill the grid cell if explicit sizing is active
        if (grid_node->rect.w > 0) {
            child->rect.w = col_w;
        }
        
        visible_col_index++;
        
        // At the end of the row, advance Y
        if (col_index == grid->columns - 1 || i == grid_node->child_count - 1) {
            current_y += max_row_h + grid->gap_y;
        }
    }
    
    // If the grid was told to shrink-to-fit, update its own rect bounds
    if (grid_node->rect.w == 0.0f) {
        grid_node->rect.w = grid->columns * col_w + (grid->columns - 1) * grid->gap_x;
    }
    if (grid_node->rect.h == 0.0f) {
        grid_node->rect.h = current_y - grid->gap_y - grid_node->rect.y; // Remove the trailing gap
    }
}

void destroy_grid_layout(GridLayout* grid) {
    if (grid) {
        free(grid);
    }
}
