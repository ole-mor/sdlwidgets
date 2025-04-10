Widgets will work similar to DOM tags in html

Core primitives:
Panel/Container: Structure, layout target, styling base. Crucial, events.
TextSpan/Label: Display text. Essential.
Image: Display images (Needs SVG support clarification - assume it requires an external lib). Essential.
TextInput: Single-line input. Essential.
TextArea: Multi-line input. Essential.
Canvas: User-defined rendering. Essential.
ScrollView: Handle overflowing content. Essential.
Link: A clickable element that triggers navigation events handled by the Router. Needs to be easily creatable. (changes state of view)

Can be implemented later:
    VideoPlayer: Integrates a multimedia library (like FFmpeg) for video playback.
    WebView: Integrates a web rendering engine (like WebKitGTK, CEF, WebView2) – a massive undertaking.

Caviat: 
We work inside view. View has a defined view state, which renders content primitives. Before render we add style classes to objects. 

Handlers:
API Requests, State hook, Routing, Events

This is so complicated bro.

Planned structure
.
├── CMakeLists.txt              // Build system configuration (CMake recommended)
│
├───docs                        // Documentation (design docs, user guides)
│   └───widgets                 // Specific documentation for each widget type
│
├───include                     // Public header files (the framework's API)
│   ├── framework.h             // Optional: Main convenience header including essentials (Facade)
│   │
│   ├───core                    // Core engine components, abstractions over SDL
│   │   ├── application.h       // Manages main loop, window, core lifecycle (Event-Driven Loop)
│   │   ├── widget_base.h       // Base widget struct, common properties (Composite: Component Base)
│   │   ├── event.h             // Framework event types, event data structures
│   │   ├── dispatcher.h        // Event dispatching interface/logic (Event-Driven Dispatcher)
│   │   └── callbacks.h         // Common callback definitions (e.g., Command struct) (Command Pattern Base)
│   │
│   ├───layouts                 // Layout algorithms/managers
│   │   ├── layout_strategy.h   // Base interface for layout algorithms (Strategy Pattern Base)
│   │   ├── layout_box.h        // Interface for Box layout (Concrete Strategy)
│   │   └── layout_grid.h       // Interface for Grid layout (Concrete Strategy)
│   │
│   └───widgets                 // Public interfaces for specific widgets
│       ├── widget_button.h     // Button interface
│       ├── widget_label.h      // Label interface
│       ├── widget_panel.h      // Panel (container) interface (Composite: Container)
│       └── widget_window.h     // Top-level window widget interface (Composite: Root)
│
├───src                         // Source code implementation files
│   ├── main.c                  // Example application entry point using the framework
│   │
│   ├───core                    // Implementation of core components
│   │   ├── application.c       // Implements main loop, SDL init/quit wrappers
│   │   ├── widget_base.c       // Implements base widget functions (memory, hierarchy)
│   │   ├── event.c             // Event structure implementation details
│   │   ├── dispatcher.c        // Implements event polling, translation, dispatch logic
│   │   └── callbacks.c         // Helper functions related to callbacks
│   │
│   ├───layouts                 // Implementation of layout algorithms
│   │   ├── layout_box.c        // Box layout logic
│   │   └── layout_grid.c       // Grid layout logic
│   │
│   └───widgets                 // Implementation of specific widgets
│       ├── widget_button.c     // Button logic (rendering, state, events) (State Pattern, Observer Pattern)
│       ├── widget_label.c      // Label logic
│       ├── widget_panel.c      // Panel logic (child management, delegation)
│       └── widget_window.c     // Window logic (interaction with core application)
│
├───examples                    // Small example programs demonstrating framework usage
│   └─── basic_window.c         // Example: Create a simple window with a button
│
├───tests                       // Unit and integration tests
│   ├───core                    // Tests for core components
│   │   └── test_widget_base.c
│   └───widgets                 // Tests for specific widgets
│       └── test_button.c
│
└───vendored                    // Third-party libraries included directly
    └───SDL                     // SDL3 source or precompiled libraries/headers
