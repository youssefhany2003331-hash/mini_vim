#include <stdio.h>
#include "vim_io.h"
#include "editor.h"

int main(int argc, char *argv[])
{
    Editor ed;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    if (!editor_init(&ed, argv[1])) {
        printf("Cannot open '%s': it cannot be read, has a line longer than %d characters, "
               "contains a zero byte, or there is no memory.\n", argv[1], MAX_LINE - 1);
        editor_free(&ed);
        return 1;
    }
    editor_run(&ed);
    clear_screen();
    editor_free(&ed);
    return 0;
}
