#include "widgets/button.h" // Adjust path as needed
#include <SDL3/SDL_log.h> // For logging

Button button_create(float x, float y, float w, float h, SDL_Color idle_color, ButtonCallback callback, void* user_data) {
    Button btn;
    btn.rect.x = x;
    btn.rect.y = y;
    btn.rect.w = w;
    btn.rect.h = h;
    btn.rect.x = x;
    btn.color_idle = idle_color;

    btn.color_hover = (SDL_Color){(Uint8)(idle_color.r + 20 > 255 ? 255 : idle_color.r + 20),
        (Uint8)(idle_color.g + 20 > 255 ? 255 : idle_color.g + 20),
        (Uint8)(idle_color.b + 20 > 255 ? 255 : idle_color.b + 20), 255};
    btn.color_pressed = (SDL_Color){(Uint8)(idle_color.r - 20 < 0 ? 0 : idle_color.r - 20),
          (Uint8)(idle_color.g - 20 < 0 ? 0 : idle_color.g - 20),
          (Uint8)(idle_color.b - 20 < 0 ? 0 : idle_color.b - 20), 255};

    btn.is_hovered = false;
    btn.is_pressed = false;
    btn.on_click = callback;
    btn.user_data = user_data;
    return btn;
}


void button_handle_event(Button* button, const SDL_Event* event, SDL_FPoint mouse_pos) {
    if (!button) return;

    bool inside = (mouse_pos.x >= button->rect.x &&
        mouse_pos.x <= button->rect.x + button->rect.w &&
        mouse_pos.y >= button->rect.y &&
        mouse_pos.y <= button->rect.y + button->rect.h);

    button->is_hovered = inside;

    if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        if (inside && event->button.button == SDL_BUTTON_LEFT) {
            button->is_pressed = true;
        } else {
            button->is_pressed = false;
        }
    } else if (event->type == SDL_EVENT_MOUSE_BUTTON_UP) {
        if (button->is_pressed && event->button.button == SDL_BUTTON_LEFT) {
            button->is_pressed = false;
            if (inside && button->on_click) {
                SDL_Log("Bjuton Clecked - invoking callback.");
                button->on_click(button->user_data);
            }
        }
    }
    if (button->is_pressed && !inside) {button->is_pressed = false; }
}


void button_render(Button* button, SDL_Renderer* renderer) {
    if (!button || !renderer ) return;

    SDL_Color current_color = button->color_idle;
    if (button->is_pressed && button->is_hovered) {
        current_color = button->color_pressed;
    } else if (button->is_hovered) {
        current_color = button->color_hover;
    }

    SDL_SetRenderDrawColor(renderer, current_color.r, current_color.g, current_color.b, current_color.a);
    SDL_RenderFillRect(renderer, &button->rect);
}
