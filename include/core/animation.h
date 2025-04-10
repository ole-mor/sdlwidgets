// include/core/animation.h (Example structure)
#ifndef FRAMEWORK_CORE_ANIMATION_H
#define FRAMEWORK_CORE_ANIMATION_H

#include <stdbool.h>
#include "widgets/shape.h" // Assuming Shape is defined here or included

typedef struct AnimationData {
    Shape* target_shape;
    bool is_animating;
    int next_direction;         // e.g., 1 for right/down, -1 for left/up
    float duration_ms;          // Duration of one move segment
    float move_amount;          // Distance to move per segment
    float current_progress;     // 0.0 to 1.0
    float start_x;              // Position at animation start
    float target_x;             // Position at animation end
    // Add start_y, target_y if animating vertically
} AnimationData;

void animation_init(AnimationData* anim, Shape* target, float duration_ms, float move_amount, int initial_direction);
void animation_trigger_move(AnimationData* anim); // No longer takes move_amount
bool animation_update(AnimationData* anim, float delta_time_sec);

#endif // FRAMEWORK_CORE_ANIMATION_H