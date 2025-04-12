#include "core/animation.h"
#include <SDL3/SDL_log.h>

void animation_init(AnimationData* anim, Widget* target, float duration_ms, float move_amount, int initial_direction) {
    if (!anim || !target) return;

    anim->target_shape = target;
    anim->is_animating = false;
    anim->next_direction = initial_direction;
    anim->duration_ms = duration_ms;
    anim->move_amount = move_amount;
    anim->current_progress = 0.0f;

    // Store initial X position
    anim->start_x = target->computed_rect.x;
    anim->target_x = anim->start_x + (initial_direction * move_amount);
}

void animation_trigger_move(AnimationData* anim) {
    if (!anim) return;

    anim->is_animating = true;
    anim->current_progress = 0.0f;

    // Set the start and target X based on the current direction
    anim->start_x = anim->target_shape->computed_rect.x;
    anim->target_x = anim->start_x + (anim->next_direction * anim->move_amount);
}

bool animation_update(AnimationData* anim, float delta_time_sec) {
    if (!anim || !anim->is_animating) return false;

    anim->current_progress += delta_time_sec;
    float progress = anim->current_progress / (anim->duration_ms / 1000.0f); // Convert ms to seconds

    if (progress >= 1.0f) {
        progress = 1.0f;
        anim->is_animating = false;
        anim->next_direction *= -1; // Reverse direction for next animation
    }

    // Interpolate position
    anim->target_shape->computed_rect.x = anim->start_x + (progress * (anim->target_x - anim->start_x));

    return true;
}