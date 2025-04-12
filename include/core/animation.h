// include/core/animation.h (Example structure)
#ifndef FRAMEWORK_CORE_ANIMATION_H
#define FRAMEWORK_CORE_ANIMATION_H

#include <stdbool.h>
#include "../core/widget_base.h"  // Changed to include widget_base.h directly

typedef struct AnimationData {
    Widget* target_shape;  // Changed from Shape* to Widget*
    bool is_animating;
    int next_direction;
    float duration_ms;
    float move_amount;
    float current_progress;
    float start_x;
    float target_x;
} AnimationData;

void animation_init(AnimationData* anim, Widget* target, float duration_ms, float move_amount, int initial_direction);
void animation_trigger_move(AnimationData* anim);
bool animation_update(AnimationData* anim, float delta_time_sec);

#endif // FRAMEWORK_CORE_ANIMATION_H