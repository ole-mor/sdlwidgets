#include "layouts/layout_box.h"
#include "core/widget_base.h"
#include <stdlib.h>
#include <string.h>

typedef struct {
    BoxLayoutConfig config;
} BoxLayoutData;

static void box_layout_arrange(struct Widget* container, struct AppContext* context) {
    if (!container || !container->children) return;
    
    BoxLayoutData* data = (BoxLayoutData*)((LayoutStrategy*)container->layout_node)->strategy_data;
    if (!data) return;

    const BoxLayoutConfig* config = &data->config;
    const SDL_FRect* bounds = &container->computed_rect;
    
    // Calculate content area after padding
    SDL_FRect content_area = {
        bounds->x + config->padding[3],
        bounds->y + config->padding[0],
        bounds->w - (config->padding[1] + config->padding[3]),
        bounds->h - (config->padding[0] + config->padding[2])
    };

    // Calculate total spacing needed and total flexible space
    float total_fixed_size = 0;
    float total_spacing = (container->child_count - 1) * config->spacing;
    bool is_horizontal = config->direction == BOX_LAYOUT_HORIZONTAL;

    // First pass: calculate fixed sizes
    for (int i = 0; i < container->child_count; i++) {
        Widget* child = container->children[i];
        if (!child || !child->visible) continue;

        if (is_horizontal) {
            total_fixed_size += child->rect.w;
        } else {
            total_fixed_size += child->rect.h;
        }
    }

    // Calculate remaining space and unit for flexible items
    float available_space = is_horizontal ? content_area.w : content_area.h;
    float remaining_space = available_space - total_fixed_size - total_spacing;
    float current_pos = is_horizontal ? content_area.x : content_area.y;

    // Second pass: position items
    for (int i = 0; i < container->child_count; i++) {
        Widget* child = container->children[i];
        if (!child || !child->visible) continue;

        // Calculate cross-axis alignment
        float cross_pos;
        if (is_horizontal) {
            switch (config->cross_alignment) {
                case ALIGN_CENTER:
                    cross_pos = content_area.y + (content_area.h - child->rect.h) / 2;
                    break;
                case ALIGN_END:
                    cross_pos = content_area.y + content_area.h - child->rect.h;
                    break;
                case ALIGN_STRETCH:
                    child->computed_rect.h = content_area.h;
                    cross_pos = content_area.y;
                    break;
                case ALIGN_START:
                default:
                    cross_pos = content_area.y;
                    break;
            }
            child->computed_rect.x = current_pos;
            child->computed_rect.y = cross_pos;
            child->computed_rect.w = child->rect.w;
            current_pos += child->rect.w + config->spacing;
        } else {
            switch (config->cross_alignment) {
                case ALIGN_CENTER:
                    cross_pos = content_area.x + (content_area.w - child->rect.w) / 2;
                    break;
                case ALIGN_END:
                    cross_pos = content_area.x + content_area.w - child->rect.w;
                    break;
                case ALIGN_STRETCH:
                    child->computed_rect.w = content_area.w;
                    cross_pos = content_area.x;
                    break;
                case ALIGN_START:
                default:
                    cross_pos = content_area.x;
                    break;
            }
            child->computed_rect.x = cross_pos;
            child->computed_rect.y = current_pos;
            child->computed_rect.h = child->rect.h;
            current_pos += child->rect.h + config->spacing;
        }
    }
}

static void box_layout_destroy(void* strategy_data) {
    free(strategy_data);
}

LayoutStrategy* box_layout_create(BoxLayoutDirection direction,
                                float spacing,
                                Alignment main_align,
                                Alignment cross_align) {
    BoxLayoutData* data = (BoxLayoutData*)malloc(sizeof(BoxLayoutData));
    if (!data) return NULL;

    data->config.direction = direction;
    data->config.spacing = spacing;
    data->config.main_alignment = main_align;
    data->config.cross_alignment = cross_align;
    memset(data->config.padding, 0, sizeof(float) * 4);

    return layout_strategy_create(box_layout_arrange, box_layout_destroy, data);
}

void box_layout_set_config(LayoutStrategy* strategy, const BoxLayoutConfig* config) {
    if (!strategy || !strategy->strategy_data || !config) return;
    BoxLayoutData* data = (BoxLayoutData*)strategy->strategy_data;
    data->config = *config;
}