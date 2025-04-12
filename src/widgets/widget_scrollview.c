#include "widgets/widget_scrollview.h"
#include "core/application.h"
#include <stdlib.h>

static void scrollview_render(Widget* widget, struct AppContext* context, SDL_Renderer* renderer) {
    ScrollViewData* data = (ScrollViewData*)widget->user_data;
    if (!data) return;

    // Store current clip rect
    SDL_Rect old_clip;
    SDL_GetRenderClipRect(renderer, &old_clip);

    // Set clip rect to scrollview bounds
    SDL_Rect clip = {
        (int)widget->computed_rect.x,
        (int)widget->computed_rect.y,
        (int)widget->computed_rect.w,
        (int)widget->computed_rect.h
    };
    SDL_SetRenderClipRect(renderer, &clip);

    // Render children with scroll offset
    for (int i = 0; i < widget->child_count; i++) {
        SDL_FRect original_rect = widget->children[i]->computed_rect;
        widget->children[i]->computed_rect.x -= data->scroll_x;
        widget->children[i]->computed_rect.y -= data->scroll_y;
        widget_render(widget->children[i], context, renderer);
        widget->children[i]->computed_rect = original_rect;
    }

    // Restore original clip rect
    SDL_SetRenderClipRect(renderer, &old_clip);
}

static bool scrollview_handle_event(Widget* widget, struct AppContext* context, const SDL_Event* event) {
    ScrollViewData* data = (ScrollViewData*)widget->user_data;
    if (!data) return false;

    switch (event->type) {
        case SDL_EVENT_MOUSE_WHEEL: {
            // Use mouse_x/mouse_y for position check in SDL3
            SDL_FPoint mouse_pos = { event->wheel.mouse_x, event->wheel.mouse_y };
            if (SDL_PointInRectFloat(&mouse_pos, &widget->computed_rect)) {
                float scroll_amount = 50.0f; // Pixels per scroll step
                // event->wheel.x and y are floats in SDL3
                scrollview_scroll_by(widget,
                    event->wheel.x * scroll_amount,
                    event->wheel.y * scroll_amount * -1.0f); // SDL3 wheel y is often inverted compared to SDL2
                return true;
            }
            break;
        }

        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            SDL_FPoint mouse_pos = { event->button.x, event->button.y };
            
            // Check vertical scrollbar
            if (data->show_vertical) {
                SDL_FRect scrollbar_rect = {
                    widget->computed_rect.x + widget->computed_rect.w - data->scrollbar_width,
                    widget->computed_rect.y,
                    data->scrollbar_width,
                    widget->computed_rect.h
                };
                if (SDL_PointInRectFloat(&mouse_pos, &scrollbar_rect)) {
                    data->is_scrolling_v = true;
                    return true;
                }
            }

            // Check horizontal scrollbar
            if (data->show_horizontal) {
                SDL_FRect scrollbar_rect = {
                    widget->computed_rect.x,
                    widget->computed_rect.y + widget->computed_rect.h - data->scrollbar_width,
                    widget->computed_rect.w - (data->show_vertical ? data->scrollbar_width : 0),
                    data->scrollbar_width
                };
                if (SDL_PointInRectFloat(&mouse_pos, &scrollbar_rect)) {
                    data->is_scrolling_h = true;
                    return true;
                }
            }
            break;
        }

        case SDL_EVENT_MOUSE_BUTTON_UP: {
            if (data->is_scrolling_h || data->is_scrolling_v) {
                data->is_scrolling_h = false;
                data->is_scrolling_v = false;
                return true;
            }
            break;
        }

        case SDL_EVENT_MOUSE_MOTION: {
            if (data->is_scrolling_h || data->is_scrolling_v) {
                if (data->is_scrolling_v) {
                    float scroll_ratio = event->motion.y / widget->computed_rect.h;
                    float target_scroll = scroll_ratio * data->content_height;
                    scrollview_scroll_to(widget, data->scroll_x, target_scroll);
                }
                if (data->is_scrolling_h) {
                    float scroll_ratio = event->motion.x / widget->computed_rect.w;
                    float target_scroll = scroll_ratio * data->content_width;
                    scrollview_scroll_to(widget, target_scroll, data->scroll_y);
                }
                return true;
            }
            break;
        }
    }

    return false;
}

static void scrollview_destroy(Widget* widget) {
    if (!widget) return;
    free(widget->user_data);
    widget->user_data = NULL;
}

Widget* scrollview_create(float x, float y, float w, float h) {
    Widget* scrollview = widget_create(x, y, w, h);
    if (!scrollview) return NULL;

    ScrollViewData* data = (ScrollViewData*)malloc(sizeof(ScrollViewData));
    if (!data) {
        widget_destroy(scrollview);
        return NULL;
    }

    // Initialize scroll data
    data->scroll_x = 0;
    data->scroll_y = 0;
    data->content_width = w;
    data->content_height = h;
    data->show_horizontal = false;
    data->show_vertical = false;
    data->scrollbar_color = (SDL_Color){100, 100, 100, 255};
    data->scrollbar_hover_color = (SDL_Color){150, 150, 150, 255};
    data->scrollbar_width = 10;
    data->is_scrolling_h = false;
    data->is_scrolling_v = false;

    scrollview->user_data = data;
    scrollview->render = scrollview_render;
    scrollview->handle_event = scrollview_handle_event;
    scrollview->destroy = scrollview_destroy;

    return scrollview;
}

void scrollview_set_content_size(Widget* scrollview, float width, float height) {
    if (!scrollview || !scrollview->user_data) return;
    
    ScrollViewData* data = (ScrollViewData*)scrollview->user_data;
    data->content_width = width;
    data->content_height = height;
    
    // Update scrollbar visibility
    data->show_horizontal = width > scrollview->computed_rect.w;
    data->show_vertical = height > scrollview->computed_rect.h;

    // Clamp scroll position to new bounds
    scrollview_scroll_to(scrollview, data->scroll_x, data->scroll_y);
}

void scrollview_set_scroll_position(Widget* scrollview, float x, float y) {
    scrollview_scroll_to(scrollview, x, y);
}

void scrollview_set_scrollbar_color(Widget* scrollview, SDL_Color color, SDL_Color hover_color) {
    if (!scrollview || !scrollview->user_data) return;
    
    ScrollViewData* data = (ScrollViewData*)scrollview->user_data;
    data->scrollbar_color = color;
    data->scrollbar_hover_color = hover_color;
}

void scrollview_set_scrollbar_width(Widget* scrollview, float width) {
    if (!scrollview || !scrollview->user_data) return;
    
    ScrollViewData* data = (ScrollViewData*)scrollview->user_data;
    data->scrollbar_width = width;
}

void scrollview_scroll_to(Widget* scrollview, float x, float y) {
    if (!scrollview || !scrollview->user_data) return;
    
    ScrollViewData* data = (ScrollViewData*)scrollview->user_data;
    
    // Clamp scroll positions
    data->scroll_x = x;
    data->scroll_y = y;
    
    if (data->scroll_x < 0) data->scroll_x = 0;
    if (data->scroll_y < 0) data->scroll_y = 0;
    
    float max_scroll_x = data->content_width - scrollview->computed_rect.w;
    float max_scroll_y = data->content_height - scrollview->computed_rect.h;
    
    if (data->scroll_x > max_scroll_x) data->scroll_x = max_scroll_x;
    if (data->scroll_y > max_scroll_y) data->scroll_y = max_scroll_y;
}

void scrollview_scroll_by(Widget* scrollview, float delta_x, float delta_y) {
    if (!scrollview || !scrollview->user_data) return;
    
    ScrollViewData* data = (ScrollViewData*)scrollview->user_data;
    scrollview_scroll_to(scrollview,
        data->scroll_x + delta_x,
        data->scroll_y + delta_y);
}