#ifndef PAGE_H
#define PAGE_H

#include "core/application.h"
#include "widgets/shape.h"
#include "widgets/button.h"
#include "core/animation.h"

typedef struct Page {
    Widget* root_widget;       // Added root widget pointer
    Widget* shape_instance;    // Changed to Widget pointer
    Widget* button_instance;   // Changed to Widget pointer
    AnimationData animation_instance;
} Page;

Page* page_create(void);
void page_destroy(Page* page);
void page_handle_event(Page* page, SDL_Event* event, AppContext* context);
void page_update(Page* page, float delta_time_sec);
void page_render(Page* page, AppContext* context);

#endif // PAGE_H