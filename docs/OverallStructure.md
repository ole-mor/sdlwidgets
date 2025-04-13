# Overall structure.

Page will link frontend scripts to the system.

Should be able to make components like like oop on top of this.

example component
*sw means sldwidget - which is the project name

const *sw button(const *ctx, const *props){
    if props.ButtonEffect.isActive{
        ctx.Redirect("dashboard");
        return 0;
    }
    return (
        <content class="relative flex justify-center items-center bg-[#ff0000] rounded-md">
            dashboard
        </content>
    )
}

main.c links to app. this above is how content inside app should look, or inside app/components/ui/button.

I need a transpiler to translate this ^ into 

Widget* create_button(AppContext* ctx, ButtonProps* props) {
    // Basic null checks for safety
    if (!ctx || !props) {
        fprintf(stderr, "Error: create_button received NULL context or props.\n");
        return NULL;
    }

    // Handle the conditional redirect
    if (props->ButtonEffect.isActive) {
        Ctx_Redirect(ctx, "dashboard");
        return NULL; // Return NULL because we redirected instead of creating a widget
    }

    // Create the main widget element (representing <content>)
    Widget* button_widget = Widget_Create("content"); // Or a more specific type like "button"
    if (!button_widget) {
        fprintf(stderr, "Error: Failed to create button widget.\n");
        return NULL;
    }

    // Define the styles from the 'class' attribute
    const char* styles[] = {
        "relative",
        "flex",
        "justify-center",
        "items-center",
        "bg-[#ff0000]",
        "rounded-md"
    };
    size_t style_count = sizeof(styles) / sizeof(styles[0]);

    // Apply the styles using the hypothetical style engine
    StyleEngine_Apply(button_widget, styles, style_count);

    // Set the text content
    Widget_SetText(button_widget, "dashboard");

    // Return the fully configured widget
    return button_widget;
}