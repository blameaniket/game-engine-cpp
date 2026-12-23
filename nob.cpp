#define NOB_IMPLEMENTATION
#define NOB_STRIP_PREFIX
#include "external/nob.h"
#include "src_build/configurer.hpp"

int main(int argc, char **argv) {
    NOB_GO_REBUILD_URSELF_PLUS(argc, argv, "external/nob.h", "src_build/configurer.hpp");

    const char *program = shift_args(&argc, &argv);
    (void)program;

    nob_log(INFO, "--- STAGE 1 ---");
    if (!mkdir_if_not_exists("build")) return 1;

    if (argc > 0) {
        const char *cmd_name = shift(argv, argc);
        if (strcmp(cmd_name, "config") == 0) {
            if (argc <= 0) {
                nob_log(ERROR, "Usage: config <windows|linux>");
                return 1;
            }
            const char *target = shift(argv, argc);
            if (!generate_config_for_target(CONFIG_PATH, target)) return 1;
            return 0;
        }
        nob_log(ERROR, "Unknown command `%s`", cmd_name);
        return 1;
    }

    if (file_exists(CONFIG_PATH) == 0) {
        if (!generate_default_config(CONFIG_PATH)) return 1;
    } else {
        nob_log(INFO, "file `%s` already exists", CONFIG_PATH);
    }

    if (!generate_config_logger(CONFIG_LOGGER_PATH)) return 1;

    Cmd cmd = {0};
    const char *stage2_src = nullptr;
    const char *stage2_bin = nullptr;

#if defined(_WIN32)
    stage2_src = "src_build/build_windows.cpp";
    stage2_bin = "build/nob_stage2.exe";
#else
    stage2_src = "src_build/build_linux.cpp";
    stage2_bin = "build/nob_stage2";
#endif

    if (nob_needs_rebuild1(stage2_bin, stage2_src)) {
        cmd_append(&cmd, "clang++", "-std=c++20", "-Wall", "-Wextra", "-ggdb",
                "-Wno-missing-field-initializers",
                "-Wno-missing-braces",
                "-Wno-missing-designated-field-initializers",
                "-I.", "-Ibuild", "-Iexternal",
                "-o", stage2_bin, stage2_src);
        if (!cmd_run(&cmd)) return 1;
    }

    cmd_append(&cmd, stage2_bin);
    da_append_many(&cmd, argv, argc);
    if (!cmd_run(&cmd)) return 1;

    return 0;
}

