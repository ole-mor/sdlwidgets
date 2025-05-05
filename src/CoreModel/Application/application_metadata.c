#include <SDL3/SDL.h>
#include <string.h>
#include "CoreModel/application_metadata.h"

static AppMetadata gAppMetadata = { "", "", "" };

static void SyncAppMetadataToSDL() {
    SDL_SetAppMetadataProperty("name", gAppMetadata.name);
    SDL_SetAppMetadataProperty("version", gAppMetadata.version);
    SDL_SetAppMetadataProperty("identifier", gAppMetadata.identifier);
}

static void SyncAppMetadataFromSDL() {
    const char* val;
    val = SDL_GetAppMetadataProperty("name");
    if (val) strncpy(gAppMetadata.name, val, sizeof(gAppMetadata.name) - 1);
    val = SDL_GetAppMetadataProperty("version");
    if (val) strncpy(gAppMetadata.version, val, sizeof(gAppMetadata.version) - 1);
    val = SDL_GetAppMetadataProperty("identifier");
    if (val) strncpy(gAppMetadata.identifier, val, sizeof(gAppMetadata.identifier) - 1);
}

const char* GetAppMetadataProperty(const char* property) {
    if (strcmp(property, "name") == 0) return gAppMetadata.name;
    if (strcmp(property, "version") == 0) return gAppMetadata.version;
    if (strcmp(property, "identifier") == 0) return gAppMetadata.identifier;
    return NULL;
}

void SetAppMetadataProperty(const char* property, const char* value) {
    if (strcmp(property, "name") == 0) {
        strncpy(gAppMetadata.name, value, sizeof(gAppMetadata.name) - 1);
        gAppMetadata.name[sizeof(gAppMetadata.name) - 1] = '\0';
    } else if (strcmp(property, "version") == 0) {
        strncpy(gAppMetadata.version, value, sizeof(gAppMetadata.version) - 1);
        gAppMetadata.version[sizeof(gAppMetadata.version) - 1] = '\0';
    } else if (strcmp(property, "identifier") == 0) {
        strncpy(gAppMetadata.identifier, value, sizeof(gAppMetadata.identifier) - 1);
        gAppMetadata.identifier[sizeof(gAppMetadata.identifier) - 1] = '\0';
    }
    SyncAppMetadataToSDL();
}

void InitializeAppMetadataFromSDL() {
    SyncAppMetadataFromSDL();
}