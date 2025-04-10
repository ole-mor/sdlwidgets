#include "core/animation.h"
#include "core/math_utils.h"
#include <SDL3/SDL_log.h>
#include <math.h>
#include <stdio.h>

void animation_init(AnimationData* anim, Shape* target, float duration_ms, float move_amount, int initial_direction) {
    if (!anim || !target || duration_ms <= 0.0f || move_amount <= 0.0f) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Invalid args for animation_init");
        if (anim) anim->target_shape = NULL; // Prevent use
        return;
    }

    anim->target_shape = target;
    anim->is_animating = false;
    anim->next_direction = (initial_direction >= 0) ? 1 : -1;
    anim->duration_ms = duration_ms;
    anim->move_amount = move_amount; // Store move amount
    anim->current_progress = 0.0f;
    anim->start_x = 0.0f;
    anim->target_x = 0.0f;
}

void animation_trigger_move(AnimationData* anim) { // Parameter move_amount removed
    if (!anim) return;
    if (anim->is_animating) {
        SDL_Log("Animation already in progress, ignoring trigger.");
        return;
    }
    if (!anim->target_shape) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Animation trigger ignored: target_shape is NULL.");
        return;
    }

    SDL_Log("Triggering animation to move %s", (anim->next_direction > 0 ? "right" : "left"));

    anim->start_x = anim->target_shape->rect.x;
    anim->target_x = anim->start_x + (anim->move_amount * anim->next_direction); // Use stored move_amount
    anim->is_animating = true;
    anim->current_progress = 0.0f;

    SDL_Log("Animation Params: StartX=%.1f, TargetX=%.1f, Duration=%.1fms", anim->start_x, anim->target_x, anim->duration_ms);

    anim->next_direction *= -1;
}

bool animation_update(AnimationData* anim, float delta_time_sec) {
    if (!anim || !anim->is_animating || !anim->target_shape) {
        return false;
    }

    float progress_delta = 0.0f;

    // Use duration_ms from struct
    if (anim->duration_ms > 0.0f) {
        progress_delta = (delta_time_sec * 1000.0f) / anim->duration_ms;
    }

    anim->current_progress += progress_delta;
    // Ensure progress doesn't significantly overshoot due to large delta_time
    if (anim->current_progress > 1.0f) {
        anim->current_progress = 1.0f;
    }

    float current_x = lerp(anim->start_x, anim->target_x, anim->current_progress);
    anim->target_shape->rect.x = current_x;

    if (anim->current_progress >= 1.0f) {
        anim->is_animating = false;
        anim->target_shape->rect.x = anim->target_x;
        SDL_Log("Animation finished at X=%.1f.", anim->target_x);
        return false;
    }

    return true;
}