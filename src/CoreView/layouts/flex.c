#include "CoreView/layouts/flex.h"
#include <stdlib.h>

FlexLayout* create_flex_layout(FlexDirection dir, bool wrap, float gap_x, float gap_y, FlexAlign justify_content, FlexAlign align_items) {
    FlexLayout* flex = (FlexLayout*)malloc(sizeof(FlexLayout));
    if (!flex) return NULL;
    
    flex->direction = dir;
    flex->wrap = wrap;
    flex->gap_x = gap_x;
    flex->gap_y = gap_y;
    flex->justify_content = justify_content;
    flex->align_items = align_items;
    
    return flex;
}

// Helper to determine main and cross axis sizes based on SizeMode
static void flex_handle_size_full(ViewNode* flex_node, ViewNode* child, FlexLayout* flex, float line_cross_size) {
    if (flex->direction == FLEX_ROW) {
        if (child->height_mode == SIZE_FULL && line_cross_size > 0.0f) {
            child->rect.h = line_cross_size;
        }
        if (child->width_mode == SIZE_FULL && flex_node->rect.w > 0.0f) {
            // Simplified: just take parent width (if no wrapping) or it acts as a block
            child->rect.w = flex_node->rect.w;
        }
    } else {
        if (child->width_mode == SIZE_FULL && line_cross_size > 0.0f) {
            child->rect.w = line_cross_size;
        }
        if (child->height_mode == SIZE_FULL && flex_node->rect.h > 0.0f) {
            child->rect.h = flex_node->rect.h;
        }
    }
}

// Justify a single line (main axis)
static void flex_apply_justify(ViewNode** line_children, int count, FlexLayout* flex, float container_main_size, float total_main_size, float start_pos, bool is_row) {
    if (count == 0) return;

    float remaining = container_main_size - total_main_size;
    if (remaining < 0) remaining = 0;

    float current_pos = start_pos;
    float gap = is_row ? flex->gap_x : flex->gap_y;

    float spacing = gap;
    if (flex->justify_content == FLEX_ALIGN_CENTER) {
        current_pos += remaining / 2.0f;
    } else if (flex->justify_content == FLEX_ALIGN_END) {
        current_pos += remaining;
    } else if (flex->justify_content == FLEX_ALIGN_SPACE_BETWEEN) {
        spacing = count > 1 ? gap + (remaining / (count - 1)) : gap;
    } else if (flex->justify_content == FLEX_ALIGN_SPACE_AROUND) {
        spacing = gap + (remaining / count);
        current_pos += spacing / 2.0f - gap / 2.0f;
    }

    for (int i = 0; i < count; i++) {
        ViewNode* child = line_children[i];
        if (is_row) {
            child->rect.x = current_pos;
            current_pos += child->rect.w + spacing;
        } else {
            child->rect.y = current_pos;
            current_pos += child->rect.h + spacing;
        }
    }
}

// Align a single line (cross axis)
static void flex_apply_align(ViewNode** line_children, int count, FlexLayout* flex, float line_cross_pos, float line_cross_size, bool is_row) {
    for (int i = 0; i < count; i++) {
        ViewNode* child = line_children[i];
        
        // Handle SIZE_FULL in cross axis
        flex_handle_size_full(child->parent, child, flex, line_cross_size);
        
        float child_cross_size = is_row ? child->rect.h : child->rect.w;
        float remaining = line_cross_size - child_cross_size;
        if (remaining < 0) remaining = 0;
        
        float pos = line_cross_pos;
        if (flex->align_items == FLEX_ALIGN_CENTER) {
            pos += remaining / 2.0f;
        } else if (flex->align_items == FLEX_ALIGN_END) {
            pos += remaining;
        }
        // FLEX_ALIGN_START is the default (pos = line_cross_pos)
        // Note: SPACE_BETWEEN/SPACE_AROUND are for justify, not typical align_items. 
        // For stretch/full, it's handled by flex_handle_size_full.
        
        if (is_row) {
            child->rect.y = pos;
        } else {
            child->rect.x = pos;
        }
    }
}

static void flex_layout_row(ViewNode* flex_node, FlexLayout* flex, float* max_total_x, float* max_total_y) {
    float current_x = flex_node->rect.x;
    float current_y = flex_node->rect.y;
    float max_line_h = 0.0f;
    float total_main_size = 0.0f;
    
    // We need to group children into lines to apply justify and align
    ViewNode** line_children = (ViewNode**)malloc(sizeof(ViewNode*) * flex_node->child_count);
    int line_count = 0;
    
    for (int i = 0; i < flex_node->child_count; i++) {
        ViewNode* child = flex_node->children[i];
        if (!child->is_visible) continue;
        
        // Handle SIZE_FULL main axis before wrapping check (simplification: it takes full container width)
        if (child->width_mode == SIZE_FULL && flex_node->rect.w > 0) {
             child->rect.w = flex_node->rect.w;
        }
        
        // Wrap check
        if (flex->wrap && flex_node->rect.w > 0 && line_count > 0) {
            if (current_x + child->rect.w > flex_node->rect.x + flex_node->rect.w) {
                // Apply align and justify to the completed line
                total_main_size -= flex->gap_x; // Remove trailing gap
                flex_apply_justify(line_children, line_count, flex, flex_node->rect.w, total_main_size, flex_node->rect.x, true);
                flex_apply_align(line_children, line_count, flex, current_y, max_line_h, true);
                
                // Move to next line
                current_x = flex_node->rect.x;
                current_y += max_line_h + flex->gap_y;
                max_line_h = 0.0f;
                total_main_size = 0.0f;
                line_count = 0;
            }
        }
        
        // Add to current line
        line_children[line_count++] = child;
        child->rect.x = current_x; // temporary
        
        current_x += child->rect.w + flex->gap_x;
        total_main_size += child->rect.w + flex->gap_x;
        if (child->rect.h > max_line_h) max_line_h = child->rect.h;
        
        // Track bounds
        if (current_x - flex->gap_x > *max_total_x) *max_total_x = current_x - flex->gap_x;
        if (current_y + child->rect.h > *max_total_y) *max_total_y = current_y + child->rect.h;
    }
    
    // Process final line
    if (line_count > 0) {
        total_main_size -= flex->gap_x;
        float container_w = flex_node->rect.w > 0 ? flex_node->rect.w : total_main_size;
        
        // If this is the only line in the container, stretch its height to fill the container
        if (current_y == flex_node->rect.y && flex_node->rect.h > max_line_h) {
            max_line_h = flex_node->rect.h;
        }
        
        flex_apply_justify(line_children, line_count, flex, container_w, total_main_size, flex_node->rect.x, true);
        flex_apply_align(line_children, line_count, flex, current_y, max_line_h, true);
    }
    
    free(line_children);
}

static void flex_layout_column(ViewNode* flex_node, FlexLayout* flex, float* max_total_x, float* max_total_y) {
    float current_x = flex_node->rect.x;
    float current_y = flex_node->rect.y;
    float max_line_w = 0.0f;
    float total_main_size = 0.0f;
    
    ViewNode** line_children = (ViewNode**)malloc(sizeof(ViewNode*) * flex_node->child_count);
    int line_count = 0;
    
    for (int i = 0; i < flex_node->child_count; i++) {
        ViewNode* child = flex_node->children[i];
        if (!child->is_visible) continue;
        
        if (child->height_mode == SIZE_FULL && flex_node->rect.h > 0) {
             child->rect.h = flex_node->rect.h;
        }
        
        if (flex->wrap && flex_node->rect.h > 0 && line_count > 0) {
            if (current_y + child->rect.h > flex_node->rect.y + flex_node->rect.h) {
                total_main_size -= flex->gap_y;
                flex_apply_justify(line_children, line_count, flex, flex_node->rect.h, total_main_size, flex_node->rect.y, false);
                flex_apply_align(line_children, line_count, flex, current_x, max_line_w, false);
                
                current_y = flex_node->rect.y;
                current_x += max_line_w + flex->gap_x;
                max_line_w = 0.0f;
                total_main_size = 0.0f;
                line_count = 0;
            }
        }
        
        line_children[line_count++] = child;
        child->rect.y = current_y; // temporary
        
        current_y += child->rect.h + flex->gap_y;
        total_main_size += child->rect.h + flex->gap_y;
        if (child->rect.w > max_line_w) max_line_w = child->rect.w;
        
        if (current_x + child->rect.w > *max_total_x) *max_total_x = current_x + child->rect.w;
        if (current_y - flex->gap_y > *max_total_y) *max_total_y = current_y - flex->gap_y;
    }
    
    if (line_count > 0) {
        total_main_size -= flex->gap_y;
        float container_h = flex_node->rect.h > 0 ? flex_node->rect.h : total_main_size;
        
        // If this is the only column in the container, stretch its width to fill the container
        if (current_x == flex_node->rect.x && flex_node->rect.w > max_line_w) {
            max_line_w = flex_node->rect.w;
        }
        
        flex_apply_justify(line_children, line_count, flex, container_h, total_main_size, flex_node->rect.y, false);
        flex_apply_align(line_children, line_count, flex, current_x, max_line_w, false);
    }
    
    free(line_children);
}

void flex_layout_update(ViewNode* flex_node) {
    if (!flex_node || !flex_node->component || flex_node->child_count == 0) return;
    
    FlexLayout* flex = (FlexLayout*)flex_node->component;
    
    float max_total_x = flex_node->rect.x;
    float max_total_y = flex_node->rect.y;
    
    if (flex->direction == FLEX_ROW) {
        flex_layout_row(flex_node, flex, &max_total_x, &max_total_y);
    } else {
        flex_layout_column(flex_node, flex, &max_total_x, &max_total_y);
    }
    
    // Shrink-to-fit flex node bounds (if SIZE_HUG)
    if (flex_node->width_mode == SIZE_HUG || (flex_node->rect.w == 0.0f && flex_node->width_mode != SIZE_FULL)) {
        flex_node->rect.w = max_total_x - flex_node->rect.x;
    }
    if (flex_node->height_mode == SIZE_HUG || (flex_node->rect.h == 0.0f && flex_node->height_mode != SIZE_FULL)) {
        flex_node->rect.h = max_total_y - flex_node->rect.y;
    }
}

void destroy_flex_layout(FlexLayout* flex) {
    if (flex) {
        free(flex);
    }
}
