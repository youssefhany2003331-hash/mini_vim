#include <stdio.h>
#include <string.h>
#include "vim_io.h"
#include "command.h"
#include "display.h"

#define CMD_MAX 128


static char *trim(char *s) {
    size_t n;
    while (*s == ' ') s++;
    n = strlen(s);
    while (n > 0 && s[n - 1] == ' ') s[--n] = '\0';
    return s;
}


static void show_prompt(void) {
    move_cursor(SCREEN_ROWS, 1);
    printf("%-*s", SCREEN_COLS - 1, "");
    move_cursor(SCREEN_ROWS, 1);
    printf(":");
    fflush(stdout);
}


static int save_file(Editor *e) {
    char msg[256];
    const char *name = e->buf.file_name ? e->buf.file_name : "[No Name]";
    if (!buffer_save(&e->buf)) {
        editor_set_message(e, "E212: Can't open file for writing");
        return 0;
    }
    snprintf(msg, sizeof(msg), "\"%s\" %dL written", name, e->buf.line_num);
    editor_set_message(e, msg);
    return 1;
}

static void execute(Editor *e, const char *cmd) {
    char msg[256];

    if (cmd[0] == '\0') {
    
    } else if (strcmp(cmd, "w") == 0) {
        save_file(e);
    } else if (strcmp(cmd, "q") == 0) {
        if (e->buf.edited)
            editor_set_message(e, "E37: No write since last change (add ! to override)");
        else
            e->running = 0;
    } else if (strcmp(cmd, "wq") == 0) {
        if (save_file(e)) e->running = 0;   
    } else if (strcmp(cmd, "q!") == 0) {
        e->running = 0;
    } else {
        snprintf(msg, sizeof(msg), "E492: Not an editor command: %s", cmd);
        editor_set_message(e, msg);
    }
}

void command_run(Editor *e) {
    char line[CMD_MAX];
    if (e == NULL) return;

    e->mode = MODE_COMMAND;
    e->message[0] = '\0';
    show_prompt();

    if (vim_read_line(line, sizeof(line)) == 0 && line[0] != VIM_KEY_ESC)
        execute(e, trim(line));        

    e->mode = MODE_NORMAL;
}