# CoreView APIs

## Core System (node.h)

| API | Description | Use | Function | Yet to be added |
| -------- | -------- | -------- | -------- | -------- |
| create_node_ext | Creates a view node with explicit size modes (hug, full, fixed) | Inputs: type, component, initial_rect, width_mode, height_mode | Node creation | |
| create_node | Creates a view node for the layout tree with fixed size | Inputs: type, component, initial_rect | Node creation | |
| node_add_child | Adds a child node to a parent node | Inputs: parent, child | Tree building | |
| layout_tree | Triggers recursive layout calculations | Inputs: node | Layout calculation | |
| sync_tree | Synchronizes calculated node rects to component structs | Inputs: node | Layout synchronization | |
| render_tree | Recursively renders the node tree | Inputs: node, renderer | Rendering | |
| destroy_tree | Destroys the node and all its children | Inputs: node | Memory management | |
| handle_event_tree | Recursively processes events for the node tree | Inputs: node, event | Event propagation | |

## Layouts

### Flex Layout (flex.h)
| API | Description | Use | Function | Yet to be added |
| -------- | -------- | -------- | -------- | -------- |
| create_flex_layout | Creates a flex layout configuration | Inputs: direction, wrap, gap_x, gap_y, justify_content, align_items | Flex container | Justify, hug/full |
| flex_layout_update | Calculates positions for flex layout | Inputs: flex_node | Layout update | |
| destroy_flex_layout | Frees the flex layout memory | Inputs: flex | Memory management | |

### Grid Layout (grid.h)
| API | Description | Use | Function | Yet to be added |
| -------- | -------- | -------- | -------- | -------- |
| create_grid_layout | Creates a grid layout configuration | Inputs: columns, gap_x, gap_y | Grid container | Wraps after column |
| grid_layout_update | Calculates positions for grid layout | Inputs: grid_node | Layout update | |
| destroy_grid_layout | Frees the grid layout memory | Inputs: grid | Memory management | |

### Box Model (boxmodel.h)
| API | Description | Use | Function | Yet to be added |
| -------- | -------- | -------- | -------- | -------- |
| create_boxmodel | Creates a box model with margins, padding, borders | Inputs: margin, padding, border_width, border_color, bg_color | Container styling | |
| boxmodel_attach | Attaches a child rect to the box model | Inputs: box, child_rect | Box connection | |
| boxmodel_set_outer_rect | Sets outer bounding box and calculates content rect | Inputs: box, new_outer | Sizing | |
| boxmodel_update_from_child | Derives outer bounding box from attached child's rect | Inputs: box | Sizing | |
| render_boxmodel | Renders the box model background and border | Inputs: box, renderer | Rendering | |
| destroy_boxmodel | Frees the box model memory | Inputs: box | Memory management | |

## Components

### Button (button.h)
| API | Description | Use | Function | Yet to be added |
| -------- | -------- | -------- | -------- | -------- |
| create_button | Creates a button component | Inputs: renderer, rect, text, font, bg_color, text_color, on_click, user_data | Button creation | |
| create_default_button | Creates a default button | Inputs: renderer | Button creation | |
| handle_event_button | Processes mouse events for the button | Inputs: button, event | Event handling | |
| render_button | Renders a standard rectangle button | Inputs: button, renderer | Rendering | |
| render_button_rounded | Renders a button with rounded corners | Inputs: renderer, button, radius | Rendering | needs to be made into a global attribute rather than component specific |
| default_button_on_click_toggle_active | Default click handler to toggle active state | Inputs: user_data | State toggle | |
| destroy_button | Frees the button memory | Inputs: button | Memory management | |

### Text (text.h)
| API | Description | Use | Function | Yet to be added |
| -------- | -------- | -------- | -------- | -------- |
| create_text | Creates a text component (static or editable field) | Inputs: renderer, x, y, text_str, font, owns_font, text_color, is_editable | Text creation | Text-alignment, size, font-options, font-style |
| create_default_text | Creates a default text component | Inputs: renderer, is_editable | Text creation | |
| handle_event_text | Processes mouse/keyboard events for editable text | Inputs: text_comp, event | Event handling | Multiline editing |
| render_text | Renders the text texture and blinking cursor | Inputs: text_comp, renderer | Rendering | |
| destroy_text | Frees the text component memory | Inputs: text_comp | Memory management | |

### Image (image.h)
| API | Description | Use | Function | Yet to be added |
| -------- | -------- | -------- | -------- | -------- |
| create_image | Creates an image component from a file path | Inputs: renderer, rect, path, user_data | Image creation | |
| create_default_image | Creates a default placeholder image component | Inputs: renderer | Image creation | |
| render_image | Renders the image texture | Inputs: image, renderer | Rendering | |
| destroy_image | Frees the image memory | Inputs: image | Memory management | |
