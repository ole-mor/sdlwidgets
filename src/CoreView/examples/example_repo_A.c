#define SDL_MAIN_HANDLED
#include "CoreView/components/button.h"
#include "CoreView/components/checkbox.h"
#include "CoreView/components/text.h"
#include "CoreView/components/image.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_log.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string.h>
#include <stdio.h>

#include "dev/dev_utils.h"
#include "sdl/sdl_utils.h"

#include "CoreView/layouts/models/boxmodel.h"
#include "CoreView/layouts/flex.h"
#include "CoreView/layouts/grid.h"

#include "CoreView/node.h"

// Data structure to pass to our fluid-resize callback
typedef struct {
    SDL_Renderer* renderer;
    ViewNode* root;
    Button* button;
    Checkbox* checkbox; // Drives visibility of the image and label
    ViewNode* image_box_node;
    ViewNode* label_node;
} AppData;

// Clean rendering function that can be called from both the main loop AND the resize callback
void do_render(AppData* data) {
    SDL_SetRenderDrawColor(data->renderer, 128, 128, 128, 255);
    SDL_RenderClear(data->renderer);

    // Dynamically toggle visibility based on checkbox state!
    data->image_box_node->is_visible = data->checkbox->is_checked;
    data->label_node->is_visible = data->checkbox->is_checked;
    
    // Recalculate layout rules dynamically!
    layout_tree(data->root);
    sync_tree(data->root);

    // One single call to draw the ENTIRE UI tree!
    render_tree(data->root, data->renderer);

    SDL_RenderPresent(data->renderer);
}

// The "Watcher" callback that macOS triggers during live-resize
bool SDLCALL resize_watcher(void* userdata, SDL_Event* event) {
    if (event->type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
        AppData* data = (AppData*)userdata;
        int new_pw = event->window.data1;
        int new_ph = event->window.data2;
        
        // Update logical size immediately
        SDL_SetRenderLogicalPresentation(data->renderer, new_pw, new_ph, SDL_LOGICAL_PRESENTATION_STRETCH);
        
        // Force a redraw while the user is dragging
        do_render(data);
    }
    return true;
}

void exampleA_1() {
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();

    SDL_Window* window = SDL_CreateWindow("SDL", 0, 0, SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY | SDL_WINDOW_MAXIMIZED);
    set_screen_to_top_corner(window);
    SDL_SetAppIcon(window, "assets/images/sdlw_logo.png");

    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
    
    int pw, ph, lw, lh;
    SDL_GetWindowSize(window, &lw, &lh);
    SDL_GetWindowSizeInPixels(window, &pw, &ph);
    float scale = (float)pw / (float)lw;
    
    SDL_SetRenderLogicalPresentation(renderer, pw, ph, SDL_LOGICAL_PRESENTATION_STRETCH);
    SDL_SetRenderScale(renderer, scale, scale);

    TTF_Font* font = TTF_OpenFont("assets/fonts/Assistant-Regular.ttf", 28);
    // This `{0, 0, 64, 32}` represents the original button. 
    // The BoxModel will take `0, 0` as the margin edge, and PUSH the button to `0 + margin + padding`.
   

    // defining button
    SDL_FRect rect = {0, 0, 64, 32};
    SDL_Color bg_color = {200, 200, 200, 255};
    SDL_Color text_color = {0, 0, 0, 255};
   
    EdgeSpacing margin = {0, 0, 0, 0};
    EdgeSpacing padding = {10, 10, 10, 10};
    SDL_Color box_border_color = {255, 0, 0, 255}; // Red border
    SDL_Color box_bg_color = {0, 0, 255, 128};     // Semi-transparent blue background

    // Create the button component
    Button* button = create_button(renderer, rect, "button", font, bg_color, text_color, default_button_on_click_toggle_active, NULL);

    // Create the checkbox component (tick the box to show/hide the image and label)
    SDL_Color cb_bg_color      = {255, 255, 255, 255};
    SDL_Color cb_symbol_color  = {255, 255, 255, 255};
    SDL_Color cb_outline_color = {160, 160, 160, 255};
    SDL_Color cb_focus_color   = { 66, 133, 244, 255};
    Checkbox* checkbox = create_checkbox(
        renderer,
        (SDL_FRect){0, 0, 24, 24},
        cb_bg_color,
        cb_symbol_color,
        cb_outline_color,
        cb_focus_color,
        default_checkbox_on_click_toggle_checked,
        NULL
    );
    
    // defined sthe box w. margins, padding, border. Margins are invisible
    BoxModel* box = create_boxmodel(margin, padding, 0.0f, box_border_color, box_bg_color);
    boxmodel_attach(box, &button->rect);
    
    BoxModel* image_box = create_boxmodel(margin, padding, 2.0f, box_border_color, box_bg_color);
    Image* logo = create_image(renderer, (SDL_FRect){0, 0, 48, 48}, "assets/images/sdlw.png", NULL);
    boxmodel_attach(image_box, &logo->rect);

    // Create DOM nodes for the raw components
    ViewNode* button_node   = create_node(NODE_BUTTON,   button,   button->rect);
    ViewNode* checkbox_node = create_node(NODE_CHECKBOX, checkbox, checkbox->rect);
    ViewNode* logo_node     = create_node(NODE_IMAGE,    logo,     logo->rect);
    
    Text* label = create_default_text(renderer, false);
    ViewNode* label_node = create_node(NODE_TEXT, label, label->rect);
    
    // Create DOM nodes for the BoxModels and attach their children
    ViewNode* box_node = create_node(NODE_BOXMODEL, box, (SDL_FRect){0,0,0,0});
    node_add_child(box_node, button_node);
    
    ViewNode* image_box_node = create_node(NODE_BOXMODEL, image_box, (SDL_FRect){0,0,0,0});
    node_add_child(image_box_node, logo_node);
    
    // Create the FlexLayout and its node
    FlexLayout* flex = create_flex_layout(FLEX_ROW, true, 10.0f, 0.0f, FLEX_ALIGN_START, FLEX_ALIGN_START);
    ViewNode* flex_node = create_node(NODE_FLEX, flex, (SDL_FRect){0, 0, 500, 300});
    
    // Add everything to the Flex layout!
    node_add_child(flex_node, box_node);
    node_add_child(flex_node, checkbox_node); // Toggle the image + label with the checkbox!
    node_add_child(flex_node, image_box_node);
    node_add_child(flex_node, label_node);
    
    // One single call calculates the ENTIRE layout tree automatically!
    layout_tree(flex_node);
    
    // Push the calculated bounds down into the internal structs
    sync_tree(flex_node);
    
    SDL_Log("Button rect after sync: %f, %f, %f, %f", button->rect.x, button->rect.y, button->rect.w, button->rect.h);

    AppData data;
    data.renderer       = renderer;
    data.root           = flex_node;
    data.button         = button;
    data.checkbox       = checkbox;
    data.image_box_node = image_box_node;
    data.label_node     = label_node;
    
    // Register the watcher for fluid real-time scaling
    SDL_AddEventWatch(resize_watcher, &data);
    
    int running = 1;
    SDL_Event event;

    // Initial render so the screen isn't blank before the first event
    do_render(&data);

    while (running) {
        // SDL_WaitEvent puts the thread to sleep (0% CPU) until an event occurs
        if (SDL_WaitEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = 0;
            }
            handle_event_tree(data.root, &event);
            
            // Process any other pending events in the queue
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT) {
                    running = 0;
                }
                handle_event_tree(data.root, &event);
            }

            // Only redraw the screen when an event has occurred
            do_render(&data);
        }
    }

    // Cleanup
    SDL_RemoveEventWatch(resize_watcher, &data);
    destroy_button(button);
    destroy_checkbox(checkbox);
    destroy_boxmodel(box);
    destroy_boxmodel(image_box);
    destroy_text(label);
    destroy_image(logo);
    destroy_tree(data.root);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();
}
