// --- NOTE: Removed 'static' ---
#include "utils/cJSON/cJSON_utils.h"
#include "utils/cJSON/cJSON.h"
#include "CoreModel/application_metadata.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h> // Include errno for error checking
#include <SDL3/SDL_log.h> // Include SDL_log for error reporting


void SaveMetadataToFile() {
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "SaveMetadataToFile: Attempting to save data."); // Added log
    cJSON *root = cJSON_CreateObject();
    if (!root) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SaveMetadataToFile: cJSON_CreateObject failed.");
        return;
    }

    // Use GetAppMetadataProperty for consistency
    const char* name = GetAppMetadataProperty("name");
    const char* version = GetAppMetadataProperty("version");
    const char* identifier = GetAppMetadataProperty("identifier");

    // Add checks before adding to JSON, though GetAppMetadataProperty should handle NULLs if designed well
    cJSON_AddStringToObject(root, "name", name ? name : "");
    cJSON_AddStringToObject(root, "version", version ? version : "");
    cJSON_AddStringToObject(root, "identifier", identifier ? identifier : "");

    char *json_str = cJSON_Print(root);
    if (!json_str) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SaveMetadataToFile: cJSON_Print failed.");
        cJSON_Delete(root);
        return;
    }

    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "SaveMetadataToFile: JSON string: %s", json_str); // Log what we intend to write

    // --- Crucial Error Check ---
    errno = 0; // Reset errno before calling fopen
    FILE *f = fopen("app_metadata.json", "w");
    if (f) {
        // Success
        fputs(json_str, f);
        fclose(f);
        SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "SaveMetadataToFile: Successfully wrote to 'app_metadata.json'.");
    } else {
        // Failure - Log the specific OS error
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SaveMetadataToFile: Failed to open 'app_metadata.json' for writing!");
        // Use strerror(errno) to get a descriptive error message
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "System Error (%d): %s", errno, strerror(errno));
        // perror("SaveMetadataToFile fopen error"); // Alternative/additional C-style error reporting to stderr
    }
    // --- End Crucial Error Check ---


    free(json_str);
    cJSON_Delete(root);
}

// --- NOTE: Removed 'static' ---
void LoadMetadataFromFile() {
    FILE *f = fopen("app_metadata.json", "r");
    if (!f) {
        // File doesn't exist or cannot be opened, maybe first run?
        // perror("Error opening metadata for reading"); // Optional: Log error
        return; // Return gracefully, defaults will be set in main
    }

    // Determine file size for reading
    fseek(f, 0, SEEK_END);
    long file_size = ftell(f);
    fseek(f, 0, SEEK_SET);

    if (file_size <= 0 || file_size > 1024 * 10) { // Add a reasonable upper limit
         fclose(f);
         // Handle invalid size error (e.g., log)
         return;
    }


    char *buffer = (char*)malloc(file_size + 1); // Allocate buffer dynamically
    if (!buffer) {
        fclose(f);
        // Handle allocation error
        return;
    }

    size_t len = fread(buffer, 1, file_size, f);
    fclose(f);

    if (len != file_size) {
         free(buffer);
         // Handle read error
         return;
    }
    buffer[len] = '\0'; // Null-terminate the buffer

    cJSON *root = cJSON_Parse(buffer);
    if (root) {
        cJSON *name_item = cJSON_GetObjectItem(root, "name");
        if (cJSON_IsString(name_item) && (name_item->valuestring != NULL)) {
            SetAppMetadataProperty("name", name_item->valuestring);
        }

        cJSON *version_item = cJSON_GetObjectItem(root, "version");
        if (cJSON_IsString(version_item) && (version_item->valuestring != NULL)) {
            SetAppMetadataProperty("version", version_item->valuestring);
        }

        cJSON *id_item = cJSON_GetObjectItem(root, "identifier");
        if (cJSON_IsString(id_item) && (id_item->valuestring != NULL)) {
            SetAppMetadataProperty("identifier", id_item->valuestring);
        }

        cJSON_Delete(root);
    } else {
        // Handle JSON parsing error (e.g., log cJSON_GetErrorPtr())
    }
    free(buffer); // Free the dynamically allocated buffer
}