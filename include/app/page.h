#ifndef PAGE_H
#define PAGE_H

#include "core/application.h"
#include "widgets/shape.h"
#include "widgets/button.h"
#include "core/animation.h"


typedef struct Page {
    Shape shape_instance;
    Button button_instance;
    AnimationData animation_instance;
} Page;


Page* page_create(void);


void page_destroy(Page* page);


void page_handle_event(Page* page, SDL_Event* event, AppContext* context);


void page_update(Page* page, float delta_time_sec);


void page_render(Page* page, AppContext* context); // Needs context for layout/renderer

#endif // PAGE_H