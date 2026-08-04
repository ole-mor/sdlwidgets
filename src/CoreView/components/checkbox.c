#include "CoreView/components/checkbox.h"

#include <SDL3/SDL.h>
#include <stdlib.h>
#include <math.h>

#define RRC_TOP_LEFT     0
#define RRC_TOP_RIGHT    1
#define RRC_BOTTOM_LEFT  2
#define RRC_BOTTOM_RIGHT 3


/* --------------------------------------------------------------------------
   Geometric checkmark
   -------------------------------------------------------------------------- */

static void draw_checkmark(SDL_Renderer* renderer, SDL_FRect rect, SDL_Color color) {
    float x = rect.x, y = rect.y, w = rect.w, h = rect.h;

    /* Three points: left arm start, bottom vertex, top-right arm end */
    float ax = x + w * 0.18f,  ay = y + h * 0.52f;
    float bx = x + w * 0.42f,  by = y + h * 0.78f;
    float cx = x + w * 0.82f,  cy = y + h * 0.22f;

    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

    /* Draw with ~2px thickness by rendering cross-offset copies */
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            SDL_RenderLine(renderer, ax + dx, ay + dy, bx + dx, by + dy);
            SDL_RenderLine(renderer, bx + dx, by + dy, cx + dx, cy + dy);
        }
    }
}


/* --------------------------------------------------------------------------
   Quarter-circle helper (shared pattern with button.c)
   -------------------------------------------------------------------------- */

static void cb_draw_filled_quarter_circle(SDL_Renderer* renderer, float cx, float cy, float radius, int quadrant) {
    if (radius < 1.0f) return;

#define CB_ARC_SEGMENTS 32
    SDL_Vertex vertices[CB_ARC_SEGMENTS + 2];
    int indices[CB_ARC_SEGMENTS * 3];
    int segments = CB_ARC_SEGMENTS;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    SDL_Color color;
    SDL_GetRenderDrawColor(renderer, &color.r, &color.g, &color.b, &color.a);
    SDL_FColor fc = { color.r / 255.0f, color.g / 255.0f, color.b / 255.0f, color.a / 255.0f };

    vertices[0].position.x = cx;
    vertices[0].position.y = cy;
    vertices[0].color = fc;

    float start_angle = 0.0f;
    switch (quadrant) {
        case RRC_TOP_LEFT:     start_angle = SDL_PI_F * 1.0f; break;
        case RRC_TOP_RIGHT:    start_angle = SDL_PI_F * 1.5f; break;
        case RRC_BOTTOM_LEFT:  start_angle = SDL_PI_F * 0.5f; break;
        case RRC_BOTTOM_RIGHT: start_angle = 0.0f; break;
        default: return;
    }

    for (int i = 0; i <= segments; ++i) {
        float angle = start_angle + (SDL_PI_F / 2.0f) * (float)i / (float)segments;
        vertices[i + 1].position.x = cx + SDL_cosf(angle) * radius;
        vertices[i + 1].position.y = cy + SDL_sinf(angle) * radius;
        vertices[i + 1].color = fc;
    }

    for (int i = 0; i < segments; ++i) {
        indices[i * 3 + 0] = 0;
        indices[i * 3 + 1] = i + 1;
        indices[i * 3 + 2] = i + 2;
    }

    SDL_RenderGeometry(renderer, NULL, vertices, segments + 2, indices, segments * 3);
}


/* --------------------------------------------------------------------------
   create_checkbox
   -------------------------------------------------------------------------- */

Checkbox* create_checkbox(
    SDL_Renderer* renderer,
    SDL_FRect rect,
    SDL_Color bg_color,
    SDL_Color symbol_color,
    SDL_Color outline_color,
    SDL_Color focus_color,
    void (*on_click)(void* user_data),
    void* user_data
) {
    /* Usage:

    SDL_FRect rect          = {10, 10, 24, 24};
    SDL_Color bg_color      = {255, 255, 255, 255};
    SDL_Color symbol_color  = {255, 255, 255, 255};
    SDL_Color outline_color = {160, 160, 160, 255};
    SDL_Color focus_color   = { 66, 133, 244, 255};

    Checkbox* cb = create_checkbox(renderer, rect,
                                   bg_color, symbol_color, outline_color, focus_color,
                                   NULL, NULL);
    */

    (void)renderer; /* No GPU resources needed — checkmark is drawn geometrically */

    Checkbox* checkbox = (Checkbox*)malloc(sizeof(Checkbox));
    if (!checkbox) return NULL;

    checkbox->rect          = rect;
    checkbox->bg_color      = bg_color;
    checkbox->symbol_color  = symbol_color;
    checkbox->outline_color = outline_color;
    checkbox->focus_color   = focus_color;
    checkbox->on_click      = on_click;
    checkbox->is_hovered    = false;
    checkbox->is_pressed    = false;
    checkbox->is_checked    = false;

    /* Default user_data to self so the built-in toggle callback works */
    checkbox->user_data = user_data ? user_data : checkbox;

    return checkbox;
}


/* --------------------------------------------------------------------------
   create_default_checkbox
   -------------------------------------------------------------------------- */

Checkbox* create_default_checkbox(SDL_Renderer* renderer) {
    /* Usage:

    Checkbox* cb = create_default_checkbox(renderer);

    */

    return create_checkbox(
        renderer,
        (SDL_FRect){10, 10, 24, 24},
        (SDL_Color){255, 255, 255, 255},  /* bg      */
        (SDL_Color){255, 255, 255, 255},  /* symbol  */
        (SDL_Color){160, 160, 160, 255},  /* outline */
        (SDL_Color){ 66, 133, 244, 255},  /* focus   */
        default_checkbox_on_click_toggle_checked,
        NULL
    );
}


/* --------------------------------------------------------------------------
   destroy_checkbox
   -------------------------------------------------------------------------- */

void destroy_checkbox(Checkbox* checkbox) {
    if (checkbox) {
        free(checkbox);
    }
}


/* --------------------------------------------------------------------------
   default_checkbox_on_click_toggle_checked
   -------------------------------------------------------------------------- */

void default_checkbox_on_click_toggle_checked(void* user_data) {
    if (!user_data) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,
                    "default_checkbox_on_click_toggle_checked called with NULL user_data");
        return;
    }
    Checkbox* checkbox = (Checkbox*)user_data;
    checkbox->is_checked = !checkbox->is_checked;
}


/* --------------------------------------------------------------------------
   handle_event_checkbox
   -------------------------------------------------------------------------- */

void handle_event_checkbox(Checkbox* checkbox, SDL_Event* event) {
    if (!checkbox || !event) return;

    switch (event->type) {
        case SDL_EVENT_MOUSE_MOTION: {
            SDL_FPoint mouse_point = { event->motion.x, event->motion.y };
            checkbox->is_hovered = SDL_PointInRectFloat(&mouse_point, &checkbox->rect);
            if (!checkbox->is_hovered) {
                checkbox->is_pressed = false;
            }
            break;
        }
        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            if (event->button.button == SDL_BUTTON_LEFT) {
                SDL_FPoint mouse_point = { (float)event->button.x, (float)event->button.y };
                if (SDL_PointInRectFloat(&mouse_point, &checkbox->rect)) {
                    checkbox->is_pressed = true;
                }
            }
            break;
        }
        case SDL_EVENT_MOUSE_BUTTON_UP: {
            if (event->button.button == SDL_BUTTON_LEFT && checkbox->is_pressed) {
                checkbox->is_pressed = false;
                SDL_FPoint mouse_point = { (float)event->button.x, (float)event->button.y };
                if (SDL_PointInRectFloat(&mouse_point, &checkbox->rect)) {
                    if (checkbox->on_click) {
                        checkbox->on_click(checkbox->user_data);
                    }
                }
            }
            break;
        }
    }
}


/* --------------------------------------------------------------------------
   render_checkbox  (flat / no rounded corners)
   -------------------------------------------------------------------------- */

void render_checkbox(SDL_Renderer* renderer, Checkbox* checkbox) {
    if (!checkbox || !renderer) return;

    /* Background: filled with accent when checked, plain bg when not */
    SDL_Color bg = checkbox->is_checked ? checkbox->focus_color : checkbox->bg_color;

    if (checkbox->is_pressed) {
        bg.r = (Uint8)SDL_max(0,   (int)bg.r - 30);
        bg.g = (Uint8)SDL_max(0,   (int)bg.g - 30);
        bg.b = (Uint8)SDL_max(0,   (int)bg.b - 30);
    } else if (checkbox->is_hovered) {
        bg.r = (Uint8)SDL_min(255, (int)bg.r + 20);
        bg.g = (Uint8)SDL_min(255, (int)bg.g + 20);
        bg.b = (Uint8)SDL_min(255, (int)bg.b + 20);
    }

    SDL_SetRenderDrawColor(renderer, bg.r, bg.g, bg.b, bg.a);
    SDL_RenderFillRect(renderer, &checkbox->rect);

    /* Outline: use focus color on hover or when checked */
    SDL_Color outline = (checkbox->is_hovered || checkbox->is_checked)
        ? checkbox->focus_color
        : checkbox->outline_color;
    SDL_SetRenderDrawColor(renderer, outline.r, outline.g, outline.b, outline.a);
    SDL_RenderRect(renderer, &checkbox->rect);

    /* Checkmark */
    if (checkbox->is_checked) {
        draw_checkmark(renderer, checkbox->rect, checkbox->symbol_color);
    }
}


/* --------------------------------------------------------------------------
   render_checkbox_rounded
   -------------------------------------------------------------------------- */

void render_checkbox_rounded(SDL_Renderer* renderer, Checkbox* checkbox, float radius) {
    if (!checkbox || !renderer) return;

    SDL_Color bg = checkbox->is_checked ? checkbox->focus_color : checkbox->bg_color;

    if (checkbox->is_pressed) {
        bg.r = (Uint8)SDL_max(0,   (int)bg.r - 40);
        bg.g = (Uint8)SDL_max(0,   (int)bg.g - 40);
        bg.b = (Uint8)SDL_max(0,   (int)bg.b - 40);
    } else if (checkbox->is_hovered) {
        bg.r = (Uint8)SDL_min(255, (int)bg.r + 20);
        bg.g = (Uint8)SDL_min(255, (int)bg.g + 20);
        bg.b = (Uint8)SDL_min(255, (int)bg.b + 20);
    }

    float max_r = SDL_min(checkbox->rect.w, checkbox->rect.h) / 2.0f;
    float r     = SDL_min(radius, max_r);
    float x = checkbox->rect.x;
    float y = checkbox->rect.y;
    float w = checkbox->rect.w;
    float h = checkbox->rect.h;

    /* Filled rounded rectangle */
    SDL_SetRenderDrawColor(renderer, bg.r, bg.g, bg.b, bg.a);

    if (r < 1.0f) {
        SDL_RenderFillRect(renderer, &checkbox->rect);
    } else {
        SDL_FRect v_rect = { x,     y + r, w,         h - 2 * r };
        SDL_FRect h_rect = { x + r, y,     w - 2 * r, h         };
        SDL_RenderFillRect(renderer, &v_rect);
        SDL_RenderFillRect(renderer, &h_rect);
        cb_draw_filled_quarter_circle(renderer, x + r,     y + r,     r, RRC_TOP_LEFT);
        cb_draw_filled_quarter_circle(renderer, x + w - r, y + r,     r, RRC_TOP_RIGHT);
        cb_draw_filled_quarter_circle(renderer, x + r,     y + h - r, r, RRC_BOTTOM_LEFT);
        cb_draw_filled_quarter_circle(renderer, x + w - r, y + h - r, r, RRC_BOTTOM_RIGHT);
    }

    /* Outline */
    SDL_Color outline = (checkbox->is_hovered || checkbox->is_checked)
        ? checkbox->focus_color
        : checkbox->outline_color;
    SDL_SetRenderDrawColor(renderer, outline.r, outline.g, outline.b, outline.a);
    SDL_RenderRect(renderer, &checkbox->rect);

    /* Checkmark */
    if (checkbox->is_checked) {
        draw_checkmark(renderer, checkbox->rect, checkbox->symbol_color);
    }
}
