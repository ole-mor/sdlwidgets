#include "core/math_utils.h"

float lerp(float start, float end, float progress) {
    progress = (progress < 0.0f) ? 0.0f : progress;
    progress = (progress > 1.0f) ? 1.0f : progress;
    return start + (end - start) * progress;
}
