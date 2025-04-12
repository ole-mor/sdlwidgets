#include "app/page.h"
#include "layouts/layout.h"
#include <stdlib.h>
#include <SDL3/SDL_log.h>

static void page_button_callback(Widget* button, void* user_data) {
    if (!user_data) return;
    Page* page = (Page*)user_data;
    animation_trigger_move(&page->animation_instance);
}

Page* page_create(void) {
    Page* page = malloc(sizeof(Page));
    if (!page) return NULL;

    page->shape_instance = shape_create(0, 0, 50.0f, 50.0f, SHAPE_RECTANGLE);
    page->button_instance = button_create(0, 0, 100.0f, 50.0f, "Animate");

    if (page->button_instance) {
        button_set_click_callback(page->button_instance, page_button_callback, page);
        SDL_Color button_color = {0, 150, 200, 255};
        button_set_colors(page->button_instance, 
                         (SDL_Color){255, 255, 255, 255},  // text color
                         button_color,                      // background color
                         (SDL_Color){0, 100, 150, 255});   // border color
    }

    animation_init(&page->animation_instance, page->shape_instance, 400.0f, 200.0f, 1);

    return page;
}

void page_destroy(Page* page) {
    if (!page) return;
    
    if (page->shape_instance) {
        widget_destroy(page->shape_instance);
    }
    if (page->button_instance) {
        widget_destroy(page->button_instance);
    }
    
    free(page);
}

void page_handle_event(Page* page, SDL_Event* event, AppContext* context) {
    if (!page || !event || !context || !context->root_layout) return;

    const LayoutNode* button_node = layout_node_find_by_id(context->root_layout, "button_area");
    if (button_node && page->button_instance) {
        SDL_FRect button_render_bounds = button_node->calculated_bounds;
        button_render_bounds.x = button_node->calculated_content_offset.x;
        button_render_bounds.y = button_node->calculated_content_offset.y;
        button_render_bounds.w -= (button_node->padding[1] + button_node->padding[3]);
        button_render_bounds.h -= (button_node->padding[0] + button_node->padding[2]);

        SDL_FRect original_bounds = page->button_instance->computed_rect;
        page->button_instance->computed_rect = button_render_bounds;
        button_handle_event(page->button_instance, context, event);
        page->button_instance->computed_rect = original_bounds;
    }
}

void page_update(Page* page, float delta_time_sec) {
    if (!page) return;
    animation_update(&page->animation_instance, delta_time_sec);
}

void page_render(Page* page, AppContext* context) {
    if (!page || !context || !context->root_layout || !context->renderer) return;

    const LayoutNode* shape_node = layout_node_find_by_id(context->root_layout, "shape_area");
    const LayoutNode* button_node = layout_node_find_by_id(context->root_layout, "button_area");

    if (shape_node && page->shape_instance) {
        SDL_FRect shape_render_area;
        shape_render_area.x = shape_node->calculated_content_offset.x;
        shape_render_area.y = shape_node->calculated_content_offset.y;
        shape_render_area.w = shape_node->calculated_bounds.w - shape_node->padding[1] - shape_node->padding[3];
        shape_render_area.h = shape_node->calculated_bounds.h - shape_node->padding[0] - shape_node->padding[2];

        page->shape_instance->computed_rect.y = shape_render_area.y + 
            (shape_render_area.h - page->shape_instance->computed_rect.h) / 2.0f;
        widget_render(page->shape_instance, context, context->renderer);
    }

    if (button_node && page->button_instance) {
        SDL_FRect button_render_bounds;
        button_render_bounds.x = button_node->calculated_content_offset.x;
        button_render_bounds.y = button_node->calculated_content_offset.y;
        button_render_bounds.w = button_node->calculated_bounds.w - button_node->padding[1] - button_node->padding[3];
        button_render_bounds.h = button_node->calculated_bounds.h - button_node->padding[0] - button_node->padding[2];
        
        page->button_instance->computed_rect = button_render_bounds;
        widget_render(page->button_instance, context, context->renderer);
    }
}