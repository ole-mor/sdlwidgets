#include "CoreView/layouts/flex.h"
#include <stdlib.h>

FlexLayout* create_flex_layout(FlexDirection dir, bool wrap, float gap_x, float gap_y) {
    FlexLayout* flex = (FlexLayout*)malloc(sizeof(FlexLayout));
    if (!flex) return NULL;
    
    flex->direction = dir;
    flex->wrap = wrap;
    flex->gap_x = gap_x;
    flex->gap_y = gap_y;
    
    return flex;
}

void flex_layout_update(ViewNode* flex_node) {
    if (!flex_node || !flex_node->component || flex_node->child_count == 0) return;
    
    FlexLayout* flex = (FlexLayout*)flex_node->component;
    
    float current_x = flex_node->rect.x;
    float current_y = flex_node->rect.y;
    
    float max_line_cross_size = 0.0f;
    float max_total_x = flex_node->rect.x;
    float max_total_y = flex_node->rect.y;
    
    for (int i = 0; i < flex_node->child_count; i++) {
        ViewNode* child = flex_node->children[i];
        if (!child->is_visible) continue;
        
        if (flex->direction == FLEX_ROW) {
            // Check for wrapping
            if (flex->wrap && flex_node->rect.w > 0) {
                if (current_x + child->rect.w > flex_node->rect.x + flex_node->rect.w && current_x > flex_node->rect.x) {
                    current_x = flex_node->rect.x;
                    current_y += max_line_cross_size + flex->gap_y;
                    max_line_cross_size = 0.0f;
                }
            }
            
            // Place the child node
            child->rect.x = current_x;
            child->rect.y = current_y;
            
            // Advance cursor
            current_x += child->rect.w + flex->gap_x;
            if (child->rect.h > max_line_cross_size) {
                max_line_cross_size = child->rect.h;
            }
            
            // Track total bounds
            if (current_x - flex->gap_x > max_total_x) max_total_x = current_x - flex->gap_x;
            if (current_y + child->rect.h > max_total_y) max_total_y = current_y + child->rect.h;
            
        } else { // FLEX_COLUMN
            // Check for wrapping
            if (flex->wrap && flex_node->rect.h > 0) {
                if (current_y + child->rect.h > flex_node->rect.y + flex_node->rect.h && current_y > flex_node->rect.y) {
                    current_y = flex_node->rect.y;
                    current_x += max_line_cross_size + flex->gap_x;
                    max_line_cross_size = 0.0f;
                }
            }
            
            // Place the child node
            child->rect.x = current_x;
            child->rect.y = current_y;
            
            // Advance cursor
            current_y += child->rect.h + flex->gap_y;
            if (child->rect.w > max_line_cross_size) {
                max_line_cross_size = child->rect.w;
            }
            
            // Track total bounds
            if (current_x + child->rect.w > max_total_x) max_total_x = current_x + child->rect.w;
            if (current_y - flex->gap_y > max_total_y) max_total_y = current_y - flex->gap_y;
        }
    }
    
    // Shrink-to-fit flex node bounds
    if (flex_node->rect.w == 0.0f || !flex->wrap) {
        flex_node->rect.w = max_total_x - flex_node->rect.x;
    }
    if (flex_node->rect.h == 0.0f || !flex->wrap) {
        flex_node->rect.h = max_total_y - flex_node->rect.y;
    }
}

void destroy_flex_layout(FlexLayout* flex) {
    if (flex) {
        free(flex);
    }
}
