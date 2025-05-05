#ifndef APPLICATION_METADATA_H
#define APPLICATION_METADATA_H

typedef struct AppMetadata {
    char name[128];
    char version[32];
    char identifier[128];
} AppMetadata;

// Get a property by name ("name", "version", "identifier")
const char* GetAppMetadataProperty(const char* property);

// Set a property by name
void SetAppMetadataProperty(const char* property, const char* value);

// Optionally, call this at startup to load from SDL's store
void InitializeAppMetadataFromSDL();


#endif