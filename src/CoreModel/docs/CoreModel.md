# CoreModel Interface Conceptual Overview

The `CoreModel` serves as the central repository for the application's data, state, and non-UI logic. It interfaces with SDL to retrieve necessary system information and provides data structures representing the application's domain, including UI element states and resources. It is designed to be independent of the View (rendering) and ViewModel (presentation logic).

## Conceptual Structure

This is a high-level C-like pseudo-structure illustrating how the parts might fit together. The actual implementation could use different patterns (e.g., singletons, contexts, service locators).

```c
// Forward declarations of structures defined in sub-modules
typedef struct AppMetadata AppMetadata;
typedef struct AppState AppState;
typedef struct DisplayCollection DisplayCollection;
typedef struct KeyboardState KeyboardState;
typedef struct MouseState MouseState;
typedef struct GamepadState GamepadState; // Assuming array or map
typedef struct ResourceManager ResourceManager;
typedef struct Clock Clock;
typedef struct FrameData FrameData;
typedef struct StorageAccess StorageAccess;
typedef struct UIElementBase UIElementBase; // Likely managed in a scene graph or list

// Main CoreModel structure
typedef struct CoreModel {
    // Application Globals
    AppMetadata appMeta;
    AppState appState;
    EnvironmentData envData; // From Application.md
    AppConfig appConfig;     // From Application.md
    SDL_PropertiesID globalProps; // From Application.md (SDL_GetGlobalProperties)

    // Display Info
    DisplayCollection displayInfo;

    // Input Snapshots
    KeyboardState currentKeyboardState;
    MouseState currentMouseState;
    // Map or List of GamepadState, JoystickState, TouchState...
    // InputState inputStates; // Aggregator structure?

    // Resources
    ResourceManager resourceManager;

    // Time
    Clock appClock;
    FrameData currentFrameData;
    // Timer management implicitly handled via SDL_Add/RemoveTimer

    // UI Element Data Store
    // This could be a flat list, tree (scene graph), or map
    // keyed by element ID.
    // Example: Map<ElementID, UIElementBase*> uiElements;
    // Example: UIElementBase* uiRoot;
    // (Management structure for all UIElements defined in UIElements.md)
    struct UIManager* uiManager; // Manages the collection of UIElement data

    // Storage
    StorageAccess storage;

} CoreModel;

// --- Core Functions Operating on the Model ---

// Initializes the CoreModel and necessary SDL subsystems based on config.
bool InitializeCoreModel(CoreModel* model, const AppConfig* initialConfig);

// Updates parts of the model that change frame-to-frame (e.g., input state, frame data).
// Called once per frame, likely before ViewModel updates.
void UpdateCoreModelPreViewModel(CoreModel* model);

// Performs updates after ViewModel/user interaction (e.g., saving state)
void UpdateCoreModelPostViewModel(CoreModel* model);

// Cleans up resources and shuts down related systems.
void ShutdownCoreModel(CoreModel* model);

// --- Accessor/Mutator Examples (Illustrative) ---

// UI Element Access (assuming a UIManager submodule)
UIElementBase* GetElementByID(CoreModel* model, const char* id);
bool AddUIElement(CoreModel* model, UIElementBase* elementData);
bool RemoveUIElement(CoreModel* model, const char* id);

// Resource Access
ImageResource* GetImage(CoreModel* model, const char* imageId);
FontResource* GetFont(CoreModel* model, const char* fontId, int size);

// Config Access
const char* GetConfigString(CoreModel* model, const char* key);
void SetConfigString(CoreModel* model, const char* key, const char* value);