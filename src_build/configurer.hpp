#pragma once

#include <errno.h>
#include <stdio.h>
#include <string.h>

#define CONFIG_PATH "./build/config.h"
#define CONFIG_LOGGER_PATH "./build/config_logger.h"

typedef struct {
    const char *cli_name;
    const char *target_name;
    const char *macro;
    bool enabled_by_default;
} Target_Flag;

static Target_Flag target_flags[] = {
    {
        .cli_name = "windows",
        .target_name = "windows",
        .macro = "ENGINE_TARGET_WINDOWS",
#if defined(_WIN32)
        .enabled_by_default = true,
#else
        .enabled_by_default = false,
#endif
    },
    {
        .cli_name = "linux",
        .target_name = "linux",
        .macro = "ENGINE_TARGET_LINUX",
#if defined(__linux__)
        .enabled_by_default = true,
#else
        .enabled_by_default = false,
#endif
    },
};

static bool write_config_file(const char *file_path, int selected_index) {
    nob_log(INFO, "Generating %s", file_path);
    FILE *f = fopen(file_path, "wb");
    if (!f) {
        nob_log(ERROR, "Could not generate %s: %s", file_path, strerror(errno));
        return false;
    }

    fprintf(f, "// Build target. Pick only one!\n");
    for (size_t i = 0; i < NOB_ARRAY_LEN(target_flags); ++i) {
        bool active = (selected_index >= 0)
            ? ((int)i == selected_index)
            : target_flags[i].enabled_by_default;

        if (active) {
            fprintf(f, "#define %s\n", target_flags[i].macro);
            fprintf(f, "#define ENGINE_TARGET_NAME \"%s\"\n", target_flags[i].target_name);
        } else {
            fprintf(f, "// #define %s\n", target_flags[i].macro);
        }
    }

    fclose(f);
    return true;
}

static bool generate_default_config(const char *file_path) {
    return write_config_file(file_path, -1);
}

static bool generate_config_for_target(const char *file_path, const char *target) {
    for (size_t i = 0; i < NOB_ARRAY_LEN(target_flags); ++i) {
        if (strcmp(target_flags[i].cli_name, target) == 0) {
            return write_config_file(file_path, (int)i);
        }
    }
    nob_log(ERROR, "Unknown target `%s` (expected `windows` or `linux`)", target);
    return false;
}

static bool generate_config_logger(const char *config_logger_path) {
    nob_log(INFO, "Generating %s", config_logger_path);
    FILE *f = fopen(config_logger_path, "wb");
    if (!f) {
        nob_log(ERROR, "Could not generate %s: %s", config_logger_path, strerror(errno));
        return false;
    }

    fprintf(f, "#pragma once\n");
    fprintf(f, "inline void log_config(Nob_Log_Level level) {\n");
    fprintf(f, "    nob_log(level, \"Target: %%s\", ENGINE_TARGET_NAME);\n");
    fprintf(f, "}\n");

    fclose(f);
    return true;
}
