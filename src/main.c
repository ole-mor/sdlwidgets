#include "core/application.h"
#include "layouts/layout.h"
#include "layouts/app_layout.h"      // Builds layout structure
#include "app/page.h"            // Manages page content
#include <SDL3/SDL_log.h>

static AppContext app_context;

int main(int argc, char* argv[]) {

    const int SCREEN_WIDTH = 800;
    const int SCREEN_HEIGHT = 600;

    if (!initialize_app(&app_context, "SDL3 Framework Example", SCREEN_WIDTH, SCREEN_HEIGHT)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Application initialization failed. Exiting.");
        return 1;
    }

    app_context.root_layout = create_app_layout_structure(&app_context);
    if (!app_context.root_layout) {
         SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to create app layout structure. Exiting.");
         cleanup_app(&app_context);
         return 1;
    }

    // Renders startup page? 
    app_context.current_page = page_create();
     if (!app_context.current_page) {
         SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to create page content. Exiting.");
         cleanup_app(&app_context);
         return 1;
    }

    run_main_loop(&app_context);

    cleanup_app(&app_context);

    return 0;
}
