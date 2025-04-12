#ifndef LAYOUT_STRATEGY_H
#define LAYOUT_STRATEGY_H

#include <SDL3/SDL_rect.h>

// Forward declarations
struct Widget;
struct AppContext;

typedef enum {
    ALIGN_START,
    ALIGN_CENTER,
    ALIGN_END,
    ALIGN_STRETCH
} Alignment;

typedef struct {
    float value;
    bool is_percent;  // true if value is percentage (0-100), false if pixels
} Dimension;

typedef struct {
    Dimension width;
    Dimension height;
    float margin[4];  // top, right, bottom, left
    float padding[4]; // top, right, bottom, left
    Alignment align_self;
} LayoutConstraints;

// Layout strategy function pointers
typedef void (*LayoutArrangeFunc)(struct Widget* container, struct AppContext* context);
typedef void (*LayoutDestroyFunc)(void* strategy_data);

typedef struct LayoutStrategy {
    LayoutArrangeFunc arrange;
    LayoutDestroyFunc destroy;
    void* strategy_data;
} LayoutStrategy;

// Common layout functions
LayoutStrategy* layout_strategy_create(LayoutArrangeFunc arrange_func, 
                                     LayoutDestroyFunc destroy_func,
                                     void* strategy_data);
void layout_strategy_destroy(LayoutStrategy* strategy);

// Helper functions
void layout_apply_constraints(SDL_FRect* rect, const LayoutConstraints* constraints, const SDL_FRect* container);

#endif // LAYOUT_STRATEGY_H