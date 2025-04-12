#ifndef LAYOUT_BOX_H
#define LAYOUT_BOX_H

#include "layout_strategy.h"

typedef enum {
    BOX_LAYOUT_HORIZONTAL,
    BOX_LAYOUT_VERTICAL
} BoxLayoutDirection;

typedef struct {
    BoxLayoutDirection direction;
    float spacing;              // Space between elements
    Alignment main_alignment;   // Alignment along the main axis
    Alignment cross_alignment;  // Alignment along the cross axis
    float padding[4];          // top, right, bottom, left
} BoxLayoutConfig;

// Create a box layout strategy
LayoutStrategy* box_layout_create(BoxLayoutDirection direction,
                                float spacing,
                                Alignment main_align,
                                Alignment cross_align);

// Helper to update box layout configuration
void box_layout_set_config(LayoutStrategy* strategy, const BoxLayoutConfig* config);

#endif // LAYOUT_BOX_H