#include "layouts/layout_strategy.h"
#include <stdlib.h>

LayoutStrategy* layout_strategy_create(LayoutArrangeFunc arrange_func,
                                     LayoutDestroyFunc destroy_func,
                                     void* strategy_data) {
    LayoutStrategy* strategy = (LayoutStrategy*)malloc(sizeof(LayoutStrategy));
    if (!strategy) return NULL;

    strategy->arrange = arrange_func;
    strategy->destroy = destroy_func;
    strategy->strategy_data = strategy_data;

    return strategy;
}

void layout_strategy_destroy(LayoutStrategy* strategy) {
    if (!strategy) return;

    if (strategy->destroy && strategy->strategy_data) {
        strategy->destroy(strategy->strategy_data);
    }
    
    free(strategy);
}

void layout_apply_constraints(SDL_FRect* rect, const LayoutConstraints* constraints, const SDL_FRect* container) {
    if (!rect || !constraints || !container) return;

    // Apply width constraint
    if (constraints->width.is_percent) {
        rect->w = container->w * (constraints->width.value / 100.0f);
    } else if (constraints->width.value > 0) {
        rect->w = constraints->width.value;
    }

    // Apply height constraint
    if (constraints->height.is_percent) {
        rect->h = container->h * (constraints->height.value / 100.0f);
    } else if (constraints->height.value > 0) {
        rect->h = constraints->height.value;
    }

    // Apply margins
    rect->x += constraints->margin[3]; // Left margin
    rect->y += constraints->margin[0]; // Top margin
    rect->w -= (constraints->margin[1] + constraints->margin[3]); // Right + Left margins
    rect->h -= (constraints->margin[0] + constraints->margin[2]); // Top + Bottom margins

    // Apply alignment if specified
    switch (constraints->align_self) {
        case ALIGN_CENTER:
            rect->x = container->x + (container->w - rect->w) / 2;
            break;
        case ALIGN_END:
            rect->x = container->x + container->w - rect->w - constraints->margin[1];
            break;
        case ALIGN_START:
            rect->x = container->x + constraints->margin[3];
            break;
        case ALIGN_STRETCH:
            // Already handled by width/height constraints
            break;
    }
}