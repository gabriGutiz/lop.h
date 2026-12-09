#include <stddef.h>

#define NOB_UNSTRIP_PREFIX
#define NOB_IMPLEMENTATION
#include "./thirdparty/nob.h"

#define CFLAGS "-Wall", "-Wextra", "-std=c99", "-D_POSIX_C_SOURCE=200112L"
#define DEBUG_FLAGS "-g", "-O0", "-DDEBUG"
#define VALGRIND_FLAGS "--leak-check=full", "--show-leak-kinds=all", "-s"

#define CFILE "lop.c"
#define CC "clang"
#define BIN "./lop"

#define CLEAR_CMD "rm", "-f", BIN
#define BUILD_CMD CC, CFLAGS, CFILE, "-o", BIN

int main(int argc, char **argv)
{
    NOB_GO_REBUILD_URSELF(argc, argv);
    Nob_Cmd cmd = {0};

    nob_cmd_append(&cmd, CLEAR_CMD);
    if (!nob_cmd_run(&cmd)) return 1;

    nob_cmd_append(&cmd, BUILD_CMD);
    if (!nob_cmd_run(&cmd)) return 1;
    return 0;
}
