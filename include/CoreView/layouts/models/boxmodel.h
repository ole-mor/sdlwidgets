#ifndef BOXMODEL_H
#define BOXMODEL_H

#include <SDL3/SDL.h>

typedef struct {
    float top;
    float right;
    float bottom;
    float left;
} EdgeSpacing;

typedef struct BoxModel BoxModel;

struct BoxModel {
    EdgeSpacing margin;    // Space outside the border
    EdgeSpacing padding;   // Space inside the border, pushing content inward
    float border_width;
    SDL_Color border_color;
    SDL_Color bg_color;
    
    SDL_FRect outer_rect;   // The total area including margins
    SDL_FRect content_rect; // The inner area where the child component lives
    
    // A pointer to the attached component's rect (e.g. &button->rect)
    SDL_FRect* target_child_rect; 
};

// Creates a new BoxModel on the heap
BoxModel* create_boxmodel(EdgeSpacing margin, EdgeSpacing padding, float border_width, SDL_Color border_color, SDL_Color bg_color);

// Attaches a target SDL_FRect (usually from a child component) to this BoxModel
void boxmodel_attach(BoxModel* box, SDL_FRect* child_rect);

// Sets the outer bounding box and automatically calculates the content rect and updates the child rect
void boxmodel_set_outer_rect(BoxModel* box, SDL_FRect new_outer);

// Derives the BoxModel's outer bounding box from the attached child's existing rect
void boxmodel_update_from_child(BoxModel* box);

// Renders the background and border of the box model
void render_boxmodel(BoxModel* box, SDL_Renderer* renderer);

// Frees the box model memory
void destroy_boxmodel(BoxModel* box);

#endif // BOXMODEL_H
