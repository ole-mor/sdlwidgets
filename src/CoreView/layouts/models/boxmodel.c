#include "CoreView/layouts/models/boxmodel.h"
#include <stdlib.h>

BoxModel* create_boxmodel(EdgeSpacing margin, EdgeSpacing padding, float border_width, SDL_Color border_color, SDL_Color bg_color) {
    BoxModel* box = (BoxModel*)malloc(sizeof(BoxModel));
    if (!box) return NULL;
    
    box->margin = margin;
    box->padding = padding;
    box->border_width = border_width;
    box->border_color = border_color;
    box->bg_color = bg_color;
    box->target_child_rect = NULL;
    
    // Initialize rects to zero
    box->outer_rect = (SDL_FRect){0, 0, 0, 0};
    box->content_rect = (SDL_FRect){0, 0, 0, 0};
    
    return box;
}

void boxmodel_attach(BoxModel* box, SDL_FRect* child_rect) {
    if (box) {
        box->target_child_rect = child_rect;
    }
}

void boxmodel_set_outer_rect(BoxModel* box, SDL_FRect new_outer) {
    if (!box) return;
    
    box->outer_rect = new_outer;
    
    // Calculate the inner content area by subtracting margin, border, and padding
    float offset_top = box->margin.top + box->border_width + box->padding.top;
    float offset_bottom = box->margin.bottom + box->border_width + box->padding.bottom;
    float offset_left = box->margin.left + box->border_width + box->padding.left;
    float offset_right = box->margin.right + box->border_width + box->padding.right;
    
    box->content_rect.x = new_outer.x + offset_left;
    box->content_rect.y = new_outer.y + offset_top;
    box->content_rect.w = new_outer.w - (offset_left + offset_right);
    box->content_rect.h = new_outer.h - (offset_top + offset_bottom);
    
    // Safety check to avoid negative dimensions
    if (box->content_rect.w < 0) box->content_rect.w = 0;
    if (box->content_rect.h < 0) box->content_rect.h = 0;
    
    // Update the attached child component's bounding box
    if (box->target_child_rect) {
        *(box->target_child_rect) = box->content_rect;
    }
}

void boxmodel_update_from_child(BoxModel* box) {
    if (!box || !box->target_child_rect) return;
    
    // Treat the child's original X,Y as the anchor for the entire BoxModel (outer_rect)
    // Treat the child's original W,H as the internal content size
    float origin_x = box->target_child_rect->x;
    float origin_y = box->target_child_rect->y;
    float content_w = box->target_child_rect->w;
    float content_h = box->target_child_rect->h;
    
    // Calculate the total offsets from margin + border + padding
    float offset_top = box->margin.top + box->border_width + box->padding.top;
    float offset_bottom = box->margin.bottom + box->border_width + box->padding.bottom;
    float offset_left = box->margin.left + box->border_width + box->padding.left;
    float offset_right = box->margin.right + box->border_width + box->padding.right;
    
    // The BoxModel's outer boundary starts exactly at the requested origin
    box->outer_rect.x = origin_x;
    box->outer_rect.y = origin_y;
    box->outer_rect.w = content_w + offset_left + offset_right;
    box->outer_rect.h = content_h + offset_top + offset_bottom;
    
    // The content rect (where the child lives) gets pushed inward by the offsets
    box->content_rect.x = origin_x + offset_left;
    box->content_rect.y = origin_y + offset_top;
    box->content_rect.w = content_w;
    box->content_rect.h = content_h;
    
    // Mutate the child's actual rect so it renders in the correct pushed-in position!
    *(box->target_child_rect) = box->content_rect;
}

void render_boxmodel(BoxModel* box, SDL_Renderer* renderer) {
    if (!box || !renderer) return;
    
    // 1. Calculate the background and border area (outer_rect minus margin)
    SDL_FRect border_rect;
    border_rect.x = box->outer_rect.x + box->margin.left;
    border_rect.y = box->outer_rect.y + box->margin.top;
    border_rect.w = box->outer_rect.w - (box->margin.left + box->margin.right);
    border_rect.h = box->outer_rect.h - (box->margin.top + box->margin.bottom);
    
    if (border_rect.w <= 0 || border_rect.h <= 0) return;
    
    // 2. Draw Background
    if (box->bg_color.a > 0) {
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, box->bg_color.r, box->bg_color.g, box->bg_color.b, box->bg_color.a);
        SDL_RenderFillRect(renderer, &border_rect);
    }
    
    // 3. Draw Border (if any)
    if (box->border_width > 0 && box->border_color.a > 0) {
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, box->border_color.r, box->border_color.g, box->border_color.b, box->border_color.a);
        
        // Simple top, bottom, left, right border rendering using rect fills
        SDL_FRect top_border = { border_rect.x, border_rect.y, border_rect.w, box->border_width };
        SDL_FRect bottom_border = { border_rect.x, border_rect.y + border_rect.h - box->border_width, border_rect.w, box->border_width };
        SDL_FRect left_border = { border_rect.x, border_rect.y, box->border_width, border_rect.h };
        SDL_FRect right_border = { border_rect.x + border_rect.w - box->border_width, border_rect.y, box->border_width, border_rect.h };
        
        SDL_RenderFillRect(renderer, &top_border);
        SDL_RenderFillRect(renderer, &bottom_border);
        SDL_RenderFillRect(renderer, &left_border);
        SDL_RenderFillRect(renderer, &right_border);
    }
}

void destroy_boxmodel(BoxModel* box) {
    if (box) {
        free(box);
    }
}
