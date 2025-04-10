#include "app/page.h"
#include "layouts/layout.h" // Need layout functions
#include <stdlib.h>
#include <SDL3/SDL_log.h>

static void page_button_callback(void* user_data) {
     if (!user_data) return;
     Page* page = (Page*)user_data;
     animation_trigger_move(&page->animation_instance);
}

Page* page_create(void) {
    Page* page = malloc(sizeof(Page));
    if (!page) return NULL;

    page->shape_instance = shape_create(0, 0, 50.0f, 50.0f, (SDL_Color){255, 0, 0, 255});
    page->button_instance = button_create(0, 0, 100.0f, 50.0f, (SDL_Color){0, 150, 200, 255},
                                        page_button_callback,
                                        page); // Pass page pointer as user_data

    animation_init(&page->animation_instance, &page->shape_instance, 400.0f, 200.0f, 1);

    return page;
}

void page_destroy(Page* page) {
    if (!page) return;
    free(page);
}

void page_handle_event(Page* page, SDL_Event* event, AppContext* context) {
    if (!page || !event || !context || !context->root_layout) return;

    const LayoutNode* button_node = layout_node_find_by_id(context->root_layout, "button_area");
    if (button_node) {
        SDL_FRect button_render_bounds = button_node->calculated_bounds;
         button_render_bounds.x = button_node->calculated_content_offset.x; // Use content area for events
         button_render_bounds.y = button_node->calculated_content_offset.y;
         button_render_bounds.w -= (button_node->padding[1] + button_node->padding[3]);
         button_render_bounds.h -= (button_node->padding[0] + button_node->padding[2]);

        // Adjust button's internal bounds temporarily for event check
        // Or modify button_handle_event to check against provided bounds
        SDL_FRect original_bounds = page->button_instance.rect;
        page->button_instance.rect = button_render_bounds; // Assuming 'rect' is the correct field for bounds
        page->button_instance.rect = original_bounds; // Restore original bounds after event handling
        button_handle_event(&page->button_instance, event, context->mouse_pos);

        page->button_instance.rect = original_bounds; // Restore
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

    if (shape_node) {
        SDL_FRect shape_render_area;
        shape_render_area.x = shape_node->calculated_content_offset.x;
        shape_render_area.y = shape_node->calculated_content_offset.y;
        shape_render_area.w = shape_node->calculated_bounds.w - shape_node->padding[1] - shape_node->padding[3];
        shape_render_area.h = shape_node->calculated_bounds.h - shape_node->padding[0] - shape_node->padding[2];

        // Ideally shape_render takes bounds, or we update shape_instance.bounds
        page->shape_instance.rect.y = shape_render_area.y + (shape_render_area.h - page->shape_instance.rect.h) / 2.0f;
        // Ensure animation operates relative to this calculated position if needed, or update start/target x based on this.
        shape_render(&page->shape_instance, context->renderer);
    }

     if (button_node) {
        SDL_FRect button_render_bounds;
         button_render_bounds.x = button_node->calculated_content_offset.x;
         button_render_bounds.y = button_node->calculated_content_offset.y;
         button_render_bounds.w = button_node->calculated_bounds.w - button_node->padding[1] - button_node->padding[3];
         button_render_bounds.h = button_node->calculated_bounds.h - button_node->padding[0] - button_node->padding[2];
        
         // Ideally button_render takes bounds, or we update button_instance.bounds
         page->button_instance.rect = button_render_bounds;
         button_render(&page->button_instance, context->renderer);
     }
}