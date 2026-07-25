#define NOB_IMPLEMENTATION

#include "nob.h"

#define BUILD_FOLDER "build/"
#define SRC_FOLDER "src"
#define PROJ_NAME "rasterbloom"

#define SRC_FOLDER_TEST "tests"
#define PROJ_NAME_TEST "tests"

static bool append_c_source_file(Nob_Walk_Entry entry) {
    Nob_Cmd *cmd = entry.data;

    if (entry.type != NOB_FILE_REGULAR) {
        return true;
    }

    if (!nob_sv_end_with(nob_sv_from_cstr(entry.path), ".c")) {
        return true;
    }

    nob_cmd_append(cmd, nob_temp_strdup(entry.path));
    return true;
}

static bool build_project(const char *src_path, const char *build_path,
                          const char *project_name) {
    Nob_Cmd cmd = {0};

    nob_cc(&cmd);
    nob_cc_flags(&cmd);

    nob_cmd_append(&cmd, "-Isrc", "-Itests");
    nob_cc_output(&cmd, nob_temp_sprintf("%s%s", build_path, project_name));

    if (!nob_walk_dir(src_path, append_c_source_file, .data = &cmd)) {
        return false;
    }

    return nob_cmd_run(&cmd);
}

static bool build_tests(void) {
    Nob_Cmd cmd = {0};

    nob_cc(&cmd);
    nob_cc_flags(&cmd);

    nob_cmd_append(&cmd, "-Isrc", "-Itests");
    nob_cmd_append(&cmd, "-DASSERTION_BREAK_ENABLED=0");
    nob_cc_output(&cmd, BUILD_FOLDER PROJ_NAME_TEST);

    if (!nob_walk_dir(SRC_FOLDER_TEST, append_c_source_file, .data = &cmd)) {
        return false;
    }

    if (!nob_walk_dir("src/core", append_c_source_file, .data = &cmd)) {
        return false;
    }

    return nob_cmd_run(&cmd);
}

int main(int argc, char **argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);

    if (!nob_mkdir_if_not_exists(BUILD_FOLDER)) return 1;

    // test
    if (!build_tests()) return 1;

    // raster
    if (!build_project(SRC_FOLDER, BUILD_FOLDER, PROJ_NAME)) return 1;

    return 0;
}
