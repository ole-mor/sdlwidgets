#ifndef FLEX_LAYOUT_H
#define FLEX_LAYOUT_H

#include <SDL3/SDL.h>
#include <stdbool.h>

#include "CoreView/node.h"

typedef enum {
    FLEX_ROW,
    FLEX_COLUMN
} FlexDirection;

typedef struct FlexLayout {
    FlexDirection direction;
    bool wrap;             // If true, wraps to next line when exceeding rect.w or rect.h
    float gap_x;           // Horizontal spacing between items
    float gap_y;           // Vertical spacing between items
} FlexLayout;

// Create a new Flex Layout data struct
FlexLayout* create_flex_layout(FlexDirection dir, bool wrap, float gap_x, float gap_y);

// Recalculates the positions of all children based on the layout rules.
void flex_layout_update(struct ViewNode* flex_node);

// Free memory
void destroy_flex_layout(FlexLayout* flex);

#endif // FLEX_LAYOUT_H
