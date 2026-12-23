#define NOB_IMPLEMENTATION
#define NOB_STRIP_PREFIX
#include "external/nob.h"
#include "build/config.h"
#include "build/config_logger.h"

static Cmd cmd = {0};

static bool build_imgui(void) {
    const char *imgui_modules[] = {
        "imgui",
        "imgui_demo",
        "imgui_draw",
        "imgui_tables",
        "imgui_widgets",
        "backends/imgui_impl_glfw",
        "backends/imgui_impl_opengl3",
    };
    const char *imgui_obj_files[NOB_ARRAY_LEN(imgui_modules)] = {};

    if (!mkdir_if_not_exists("build/imgui")) return false;
    if (!mkdir_if_not_exists("build/imgui/backends")) return false;

    for (size_t i = 0; i < NOB_ARRAY_LEN(imgui_modules); ++i) {
        const char *input_path  = temp_sprintf("external/imgui/%s.cpp", imgui_modules[i]);
        const char *output_path = temp_sprintf("build/imgui/%s.o", imgui_modules[i]);
        imgui_obj_files[i] = output_path;

        if (nob_needs_rebuild1(output_path, input_path)) {
            cmd.count = 0;
            cmd_append(&cmd,
                       "clang++", "-std=c++20", "-O2", "-fPIC",
                       "-Iexternal/imgui",
                       "-Iexternal/imgui/backends",
                       "-Iexternal/glfw/include",
                       "-c", input_path,
                       "-o", output_path);
            if (!cmd_run(&cmd)) return false;
        }
    }

    const char *archive_path = "build/imgui/libimgui.a";
    if (nob_needs_rebuild(archive_path, imgui_obj_files, NOB_ARRAY_LEN(imgui_obj_files))) {
        cmd.count = 0;
        cmd_append(&cmd, "ar", "-crs", archive_path);
        for (size_t i = 0; i < NOB_ARRAY_LEN(imgui_modules); ++i) {
            cmd_append(&cmd, imgui_obj_files[i]);
        }
        if (!cmd_run(&cmd)) return false;
    }

    return true;
}

static bool build_glad(void) {
    if (!mkdir_if_not_exists("build/glad")) return false;

    const char *input_path = "external/glad/src/glad.c";
    const char *obj_path   = "build/glad/glad.o";

    if (nob_needs_rebuild1(obj_path, input_path)) {
        cmd.count = 0;
        cmd_append(&cmd, "clang", "-O2", "-fPIC", "-Iexternal/glad/include", "-c", input_path, "-o", obj_path);
        if (!cmd_run(&cmd)) return false;
    }

    const char *archive_path = "build/glad/libglad.a";
    if (nob_needs_rebuild1(archive_path, obj_path)) {
        cmd.count = 0;
        cmd_append(&cmd, "ar", "-crs", archive_path, obj_path);
        if (!cmd_run(&cmd)) return false;
    }

    return true;
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    nob_log(INFO, "--- STAGE 2 (linux) ---");
    log_config(INFO);

    if (!build_imgui()) return 1;
    if (!build_glad()) return 1;

    const char *bin_path = "build/app";
    const char *src_files[] = {
        "src/main.cpp",
        "src/game.cpp",
        "src/renderer/window.cpp",
        "src/renderer/input.cpp",
        "src/renderer/renderer.cpp",
        "src/renderer/texture.cpp",
        "src/renderer/shader.cpp",
        "src/renderer/vao.cpp",
        "src/renderer/vbo.cpp",
        "src/renderer/imgui_layer.cpp",
        "src/utils/color.cpp",
        "src/utils/math.cpp",
    };
    if (nob_needs_rebuild(bin_path, src_files, NOB_ARRAY_LEN(src_files))) {
        cmd.count = 0;
        cmd_append(&cmd, "clang++", "-std=c++20", "-Wextra", "-Wall", "-ggdb");
        cmd_append(&cmd, 
                "-I.", "-Ibuild",
                "-Iexternal/glfw/include",
                "-Iexternal/glad/include",
                "-Iexternal/imgui",
                "-Iexternal/imgui/backends",
                "-Iexternal/freetype/include",
                "-Lexternal/glfw/build/src",
                "-Lbuild/imgui",
                "-Lexternal/freetype/objs/.libs/",
                "-Lbuild/glad");

        cmd_append(&cmd, "-o", bin_path);
        for (size_t i = 0; i < NOB_ARRAY_LEN(src_files); i++) {
            cmd_append(&cmd, src_files[i]);
        }

        cmd_append(&cmd, 
                "-l:libglfw3.a",
                "-l:libglad.a",
                "-l:libfreetype.a",
                "-l:libimgui.a",
                "-lGL", "-lX11", "-lpthread", "-ldl", "-lm");

        if (!cmd_run(&cmd)) return 1;
    }

    return 0;
}
