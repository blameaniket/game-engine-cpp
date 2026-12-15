
#define NOB_IMPLEMENTATION
#define NOB_STRIP_PREFIX
#include "external/nob.h"

int main(int argc, char **argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);

    const char *program_name = shift(argv, argc);
    UNUSED(program_name);

    const char *cpp_standard = "-std=c++23";
    const char *compile_args[] = { "-Wall", "-Wextra" };
    // const char *compile_args[] = { };
    const char *include_dirs[] = {
        "-I./external/",
        "-I./external/glad/include/",
        "-I./external/glfw/include/",
        "-I./external/imgui/",
        "-I./external/imgui/backends/",
        "-I./external/freetype/include/",
    };
    const char *lib_dirs[] = {
        "-L./external/glad/",
        "-L./external/glfw/lib-mingw-w64/",
        "-L./external/freetype/",
        "-L./external/imgui/build/",
    };
    const char *libs[] = { "-lglfw3", "-lfreetype", "-lglad", "-lopengl32", 
        "-lgdi32", "-lwinmm", "-limgui", "-ldwmapi" };

    const char *binary_path = "build/app.exe";
    const char *source_files[] = {
        "src/main.cpp",
        "src/input/input.cpp",
        "src/window.cpp",
        "src/renderer/renderer.cpp",
        "src/renderer/shader.cpp",
        "src/renderer/vao.cpp",
        "src/renderer/vbo.cpp",
        "src/utils/color.cpp",
    };

    bool should_run = false;
    bool should_export_flags = false;
    while (argc > 0) {
        const char *arg = shift(argv, argc);
        if (strcmp(arg, "run") == 0) {
            should_run = true;
        } else if (strcmp(arg, "export_compile_flags") == 0) {
            should_export_flags = true;
        } else {
            nob_log(ERROR, "Unknown argument: %s", arg);
            nob_log(INFO, "Usage: ./nob [run] [export_compile_flags]");
            return 1;
        }
    }

    if (should_export_flags) {
        String_Builder sb = {0};

        sb_append_cstr(&sb, cpp_standard);
        sb_append_cstr(&sb, "\n");
        for (size_t i = 0; i < ARRAY_LEN(compile_args); ++i) {
            sb_append_cstr(&sb, compile_args[i]);
            sb_append_cstr(&sb, "\n");
        }

        for (size_t i = 0; i < ARRAY_LEN(include_dirs); ++i) {
            sb_append_cstr(&sb, include_dirs[i]);
            sb_append_cstr(&sb, "\n");
        }

        if (!write_entire_file("compile_flags.txt", sb.items, sb.count)) return 1;
        sb_free(sb);
        nob_log(INFO, "Generated compile_flags.txt");
        return 0;
    }

    if (!mkdir_if_not_exists("build")) return 1;

    Cmd cmd = {0};

    // actual build done here ----->
    if (nob_needs_rebuild(binary_path, source_files, ARRAY_LEN(source_files))) {
        cmd_append(&cmd, "clang++", cpp_standard);
        da_append_many(&cmd, compile_args, ARRAY_LEN(compile_args));
        da_append_many(&cmd, include_dirs, ARRAY_LEN(include_dirs));
        da_append_many(&cmd, lib_dirs, ARRAY_LEN(lib_dirs));

        cmd_append(&cmd, "-o", binary_path);
        da_append_many(&cmd, source_files, ARRAY_LEN(source_files));

        da_append_many(&cmd, libs, ARRAY_LEN(libs));
        if (!cmd_run(&cmd)) return 1;
    }

    if (should_run) {
        cmd_append(&cmd, "./build/app.exe");
        if (!cmd_run(&cmd)) return 1;
    }

    return 0;
}
