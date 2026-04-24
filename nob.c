#define NOB_IMPLEMENTATION
#include "thirdparty/nob.h"


#define SRC_DIR "src/"
#define BUILD_DIR "build/"

#define RAYLIB_SRC "thirdparty/raylib-6.0/src/"

// TODO: CHANGE THIS
#define APP_NAME "App"

static bool build_raylib(void) {
    Nob_Cmd cmd = {0};

    nob_cmd_append(&cmd, "make", "-C", RAYLIB_SRC);
    return nob_cmd_run_sync(cmd);
}

int main(int argc, char **argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);

    if (!build_raylib()) return 1;

    const char *build_mode = "-d";
    if (argc > 1) build_mode = argv[1];

    if (!mkdir_if_not_exists(BUILD_DIR)) return 1;

    Nob_Cmd cmd = {0};
    nob_cmd_append(&cmd, "gcc", SRC_DIR"main.c", "-o", BUILD_DIR APP_NAME);

    if (strcmp(build_mode, "-d") == 0)
        nob_cmd_append(&cmd, "-ggdb", "-Wall", "-Wextra", "-O0");
    else
        nob_cmd_append(&cmd, "-O3");

#if defined(__linux__)
    nob_cmd_append(&cmd, "-L"RAYLIB_SRC, "-lraylib", "-lm", "-lpthread", "-lGL", "-lrt", "-lX11");

// Those aren't tested
#elif defined(_WIN32)
    nob_cmd_append(&cmd, "-L"RAYLIB_SRC, "-lraylib", "-lopengl32", "-lgdi32", "-lwinmm");
#elif defined(__APPLE__)
    nob_cmd_append(&cmd, "-L"RAYLIB_SRC, "-lraylib",
        "-framework", "OpenGL",
        "-framework", "Cocoa",
        "-framework", "IOKit",
        "-framework", "CoreVideo"
    );
#endif

    if (!nob_cmd_run_sync(cmd)) return 1;

    return 0;
}

