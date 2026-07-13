#ifndef FLEX_LAYOUT_H
#define FLEX_LAYOUT_H

#include <SDL3/SDL.h>
#include <stdbool.h>

#include "CoreView/node.h"

typedef enum {
    FLEX_ROW,
    FLEX_COLUMN
} FlexDirection;

typedef enum {
    FLEX_ALIGN_START,
    FLEX_ALIGN_CENTER,
    FLEX_ALIGN_END,
    FLEX_ALIGN_SPACE_BETWEEN,
    FLEX_ALIGN_SPACE_AROUND
} FlexAlign;

typedef struct FlexLayout {
    FlexDirection direction;
    bool wrap;             // If true, wraps to next line when exceeding rect.w or rect.h
    float gap_x;           // Horizontal spacing between items
    float gap_y;           // Vertical spacing between items
    FlexAlign justify_content;
    FlexAlign align_items;
} FlexLayout;

// Create a new Flex Layout data struct
FlexLayout* create_flex_layout(FlexDirection dir, bool wrap, float gap_x, float gap_y, FlexAlign justify_content, FlexAlign align_items);

// Recalculates the positions of all children based on the layout rules.
void flex_layout_update(struct ViewNode* flex_node);

// Free memory
void destroy_flex_layout(FlexLayout* flex);

#endif // FLEX_LAYOUT_H
