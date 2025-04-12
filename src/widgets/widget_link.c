#include "widgets/widget_link.h"
#include "core/application.h"
#include "core/event.h"
#include "core/font_manager.h"
#include <stdlib.h>
#include <string.h>

static void update_texture(Widget* widget, SDL_Renderer* renderer) {
    LinkData* data = (LinkData*)widget->user_data;
    if (!data || !data->text) return;

    // Clean up old texture
    if (data->text_texture) {
        SDL_DestroyTexture(data->text_texture);
        data->text_texture = NULL;
    }

    // Setup font configuration
    FontConfig font_config = {
        .family = "default",
        .size = 16,
        .weight = FONT_WEIGHT_NORMAL,
        .style = FONT_STYLE_UNDERLINE,  // Links are typically underlined
        .alignment = TEXT_ALIGN_LEFT
    };

    // Use current color based on state
    SDL_Color current_color;
    if (data->is_pressed) {
        current_color = data->active_color;
    } else if (data->is_hovered) {
        current_color = data->hover_color;
    } else {
        current_color = data->text_color;
    }

    // Render text
    SDL_Surface* text_surface = font_manager_render_text(
        data->text,
        &font_config,
        current_color
    );

    if (text_surface) {
        data->text_texture = SDL_CreateTextureFromSurface(renderer, text_surface);
        SDL_DestroySurface(text_surface);
    }
    
    data->needs_update = false;
}

static void link_render(Widget* widget, struct AppContext* context, SDL_Renderer* renderer) {
    LinkData* data = (LinkData*)widget->user_data;
    if (!data) return;

    // Update texture if needed
    if (data->needs_update) {
        update_texture(widget, renderer);
    }

    // Draw the text texture
    if (data->text_texture) {
        SDL_RenderTexture(renderer, data->text_texture, NULL, &widget->computed_rect);
    }
}

static bool link_handle_event(Widget* widget, struct AppContext* context, const SDL_Event* event) {
    LinkData* data = (LinkData*)widget->user_data;
    if (!data) return false;

    switch (event->type) {
        case SDL_EVENT_MOUSE_MOTION: {
            // Use float coordinates
            SDL_FPoint mouse_pos = { event->motion.x, event->motion.y };
            bool was_hovered = data->is_hovered;
            data->is_hovered = SDL_PointInRectFloat(&mouse_pos, &widget->computed_rect);
            
            if (was_hovered != data->is_hovered) {
                data->needs_update = true;
            }
            return data->is_hovered;
        }

        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            if (event->button.button == SDL_BUTTON_LEFT) {
                // Use float coordinates
                SDL_FPoint mouse_pos = { event->button.x, event->button.y };
                if (SDL_PointInRectFloat(&mouse_pos, &widget->computed_rect)) {
                    data->is_pressed = true;
                    data->needs_update = true;
                    return true;
                }
            }
            break;
        }

        case SDL_EVENT_MOUSE_BUTTON_UP: {
            if (event->button.button == SDL_BUTTON_LEFT && data->is_pressed) {
                // Use float coordinates
                SDL_FPoint mouse_pos = { event->button.x, event->button.y };
                data->is_pressed = false;
                data->needs_update = true;

                // If mouse is still over the link, trigger navigation
                if (SDL_PointInRectFloat(&mouse_pos, &widget->computed_rect)) {
                    // Call click callback if set
                    if (data->click_callback) {
                        data->click_callback(widget, data->target, data->callback_data);
                    }

                    // Create and dispatch navigation event
                    FrameworkEvent* nav_event = create_navigation_event(data->target);
                    if (nav_event) {
                        event_queue_push(nav_event);
                        free(nav_event);
                    }
                    return true;
                }
            }
            break;
        }
    }

    return false;
}

static void link_destroy(Widget* widget) {
    if (!widget) return;
    
    LinkData* data = (LinkData*)widget->user_data;
    if (data) {
        if (data->text) free(data->text);
        if (data->target) free(data->target);
        if (data->text_texture) SDL_DestroyTexture(data->text_texture);
        free(data);
    }
    widget->user_data = NULL;
}

Widget* link_create(float x, float y, float w, float h, const char* text, const char* target) {
    Widget* link = widget_create(x, y, w, h);
    if (!link) return NULL;

    LinkData* data = (LinkData*)calloc(1, sizeof(LinkData));
    if (!data) {
        widget_destroy(link);
        return NULL;
    }

    // Initialize data
    data->text = text ? strdup(text) : NULL;
    data->target = target ? strdup(target) : NULL;
    data->text_color = (SDL_Color){0, 0, 255, 255};  // Default link blue
    data->hover_color = (SDL_Color){128, 0, 255, 255};
    data->active_color = (SDL_Color){255, 0, 0, 255};
    data->is_hovered = false;
    data->is_pressed = false;
    data->text_texture = NULL;
    data->needs_update = true;
    data->click_callback = NULL;
    data->callback_data = NULL;

    link->user_data = data;
    link->render = link_render;
    link->handle_event = link_handle_event;
    link->destroy = link_destroy;

    return link;
}

void link_set_text(Widget* link, const char* text) {
    if (!link || !link->user_data) return;
    
    LinkData* data = (LinkData*)link->user_data;
    if (data->text) free(data->text);
    data->text = text ? strdup(text) : NULL;
    data->needs_update = true;
}

void link_set_target(Widget* link, const char* target) {
    if (!link || !link->user_data) return;
    
    LinkData* data = (LinkData*)link->user_data;
    if (data->target) free(data->target);
    data->target = target ? strdup(target) : NULL;
}

void link_set_colors(Widget* link, SDL_Color text, SDL_Color hover, SDL_Color active) {
    if (!link || !link->user_data) return;
    
    LinkData* data = (LinkData*)link->user_data;
    data->text_color = text;
    data->hover_color = hover;
    data->active_color = active;
    data->needs_update = true;
}

void link_set_click_callback(Widget* link, LinkClickCallback callback, void* user_data) {
    if (!link || !link->user_data) return;
    
    LinkData* data = (LinkData*)link->user_data;
    data->click_callback = callback;
    data->callback_data = user_data;
}