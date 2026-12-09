#define NOB_WARN_DEPRECATED
#define NOB_UNSTRIP_PREFIX
#define NOB_EXPERIMENTAL_TRACE_CMD_RUN_FAIL
#define NOB_IMPLEMENTATION
#include "nob.h"

//#if defined(__clang__) || defined(_MSC_VER)
#if defined(_WIN32)
#  define ODIR  "build-win32"
#  define CC   "clang"
#  define EXE  ".exe"
#else
#  define ODIR  "build-linux"
#  if defined(__clang__)
#    define CC   "clang"
#  else
#    define CC   "cc"
#  endif
#  define EXE  ""
#endif

static void
cflags (Nob_Cmd* cmd)
{
    nob_cmd_append(cmd, "-std=gnu23", "-fdefer-ts");
    nob_cmd_append(cmd, "-Iinclude");
    nob_cmd_append(cmd, "-Wall", "-Wreturn-type");
    nob_cmd_append(cmd, "-Wno-unused-function");
    nob_cmd_append(cmd, "-Werror");
#if defined(_WIN32)
    nob_cmd_append(cmd, "-D_CRT_SECURE_NO_WARNINGS");
#endif
#if defined(_WIN32)
    nob_cmd_append(cmd, "-g");
#else
    nob_cmd_append(cmd, "-ggdb", "-fsanitize=address");
#endif
}

static void
ldflags (Nob_Cmd* cmd)
{
#if defined(_WIN32)
#else
    nob_cmd_append(cmd, "-fsanitize=address");
#endif
}

int
main (int argc, char** argv)
{
    NOB_GO_REBUILD_URSELF_PLUS(argc, argv, "nob.h");

    Nob_Cmd cmd = {0};

    if (!nob_mkdir_if_not_exists(ODIR)) return 1;

    Nob_File_Paths choir_sources = {0};
    Nob_File_Paths choir_objects = {0};

    if (!nob_read_entire_dir("lib/choir", &choir_sources)) return 1;

    for (size_t i = 0; i < choir_sources.count; i++) {
        const char* source_name = choir_sources.items[i];
        if (*source_name == '.') continue;

        size_t source_name_len = strlen(source_name);
        if (source_name_len < 2 || 0 != strncmp(source_name + source_name_len - 2, ".c", 2)) {
            continue;
        }

        const char* source_path = nob_temp_sprintf("lib/choir/%s", source_name);
        const char* object_path = nob_temp_sprintf(ODIR "/choir-%s.o", source_name);
        nob_da_append(&choir_objects, object_path);

        nob_cmd_append(&cmd, CC);
        nob_cmd_append(&cmd, "-c", source_path);
        nob_cmd_append(&cmd, "-o", object_path);
        cflags(&cmd);
        if (!nob_cmd_run(&cmd, 0)) return 1;
    }

    const char* choir_main_object_path = ODIR "/choir-Main.c.o";
    nob_cmd_append(&cmd, CC);
    nob_cmd_append(&cmd, "-c", "src/choir/Main.c");
    nob_cmd_append(&cmd, "-o", choir_main_object_path);
    cflags(&cmd);
    if (!nob_cmd_run(&cmd, 0)) return 1;

#if defined(_WIN32)
    nob_cmd_append(&cmd, "lib", "/NOLOGO", "/OUT:" ODIR "/choir.lib");
#else
    nob_cmd_append(&cmd, "ar", "rcs", ODIR"/libchoir.a");
#endif
    nob_da_append_many(&cmd, choir_objects.items, choir_objects.count);
    if (!nob_cmd_run(&cmd, 0)) return 1;

    nob_cmd_append(&cmd, CC);
    nob_cmd_append(&cmd, "-o", ODIR"/choir" EXE);
    nob_da_append_many(&cmd, choir_objects.items, choir_objects.count);
    nob_cmd_append(&cmd, choir_main_object_path);
    ldflags(&cmd);
    if (!nob_cmd_run(&cmd, 0)) return 1;

    Nob_File_Paths cinder_sources = {0};
    Nob_File_Paths cinder_objects = {0};

    if (!nob_read_entire_dir("lib/cinder", &cinder_sources)) return 1;

    for (size_t i = 0; i < cinder_sources.count; i++) {
        const char* source_name = cinder_sources.items[i];
        if (*source_name == '.') continue;

        size_t source_name_len = strlen(source_name);
        if (source_name_len < 2 || 0 != strncmp(source_name + source_name_len - 2, ".c", 2)) {
            continue;
        }

        const char* source_path = nob_temp_sprintf("lib/cinder/%s", source_name);
        const char* object_path = nob_temp_sprintf(ODIR "/cinder-%s.o", source_name);
        nob_da_append(&cinder_objects, object_path);

        nob_cmd_append(&cmd, CC);
        nob_cmd_append(&cmd, "-c", source_path);
        nob_cmd_append(&cmd, "-o", object_path);
        cflags(&cmd);
        if (!nob_cmd_run(&cmd, 0)) return 1;
    }

    const char* cinder_main_object_path = ODIR "/cinder-Main.c.o";
    nob_cmd_append(&cmd, CC);
    nob_cmd_append(&cmd, "-c", "src/cinder/Main.c");
    nob_cmd_append(&cmd, "-o", cinder_main_object_path);
    cflags(&cmd);
    if (!nob_cmd_run(&cmd, 0)) return 1;

#if defined(_WIN32)
    nob_cmd_append(&cmd, "lib", "/NOLOGO", "/OUT:" ODIR "/cinder.lib");
#else
    nob_cmd_append(&cmd, "ar", "rcs", ODIR"/libcinder.a");
#endif
    nob_da_append_many(&cmd, cinder_objects.items, cinder_objects.count);
    if (!nob_cmd_run(&cmd, 0)) return 1;

    nob_cmd_append(&cmd, CC);
    nob_cmd_append(&cmd, "-o", ODIR"/cinder" EXE);
    nob_da_append_many(&cmd, cinder_objects.items, cinder_objects.count);
    nob_cmd_append(&cmd, cinder_main_object_path);
    ldflags(&cmd);
    if (!nob_cmd_run(&cmd, 0)) return 1;

    return 0;
}
