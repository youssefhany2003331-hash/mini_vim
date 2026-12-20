#include <stdio.h>
#include "editor.h"
#include "vim_io.h"

int main(int argc, char *argv[]) {
    Editor ed;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    if (!editor_init(&ed, argv[1])) {
        fprintf(stderr, "Error: cannot load file '%s'\n", argv[1]);
        return 1;
    }

    editor_run(&ed);
    editor_free(&ed);

    clear_screen();          /* leave the terminal clean after quitting */
    move_cursor(1, 1);
    fflush(stdout);
    return 0;
}