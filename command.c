#include <stdio.h>
#include <string.h>
#include "vim_io.h"
#include "command.h"
#include "buffer.h"

static char *trim(char *s){
    size_t n;
    while (*s == ' ') s++;
    n = strlen(s);
    while (n > 0 && s[n - 1] == ' ') s[--n] = '\0';
    return s;
}

static int save_file(Editor *ed){
    char msg[256];
    const char *name = ed->buffer.file_name ? ed->buffer.file_name : "[No Name]";
    if (!buffer_save(&ed->buffer)){
        editor_set_message(ed, "E212: Can't open file for writing");
        return 0;
    }
    snprintf(msg, sizeof(msg), "\"%s\" %dL written", name, ed->buffer.line_num);
    editor_set_message(ed, msg);
    return 1;
}

static void command_run(Editor *ed){
    char msg[256];
    char *cmd;
    if (ed == NULL) return;
    cmd = trim(ed->command);
    if (cmd[0] == '\0') return;

    if (strcmp(cmd, "w") == 0){
        save_file(ed);
    } else if (strcmp(cmd, "q") == 0){
        if (ed->buffer.edited)
            editor_set_message(ed, "E37: No write since last change (add ! to override)");
        else
            ed->running = 0;
    } else if (strcmp(cmd, "wq") == 0){
        if (save_file(ed)) ed->running = 0;
    } else if (strcmp(cmd, "q!") == 0){
        ed->running = 0;
    } else {
        snprintf(msg, sizeof(msg), "E492: Not an editor command: %s", cmd);
        editor_set_message(ed, msg);
    }
}

void command_start(Editor *ed){
    ed->mode = COMMAND_MODE;
    ed->command_len = 0;
    ed->command[0] = '\0';
}

void command_key(Editor *ed, int key){
    if (ed == NULL) return;
    if (key == VIM_KEY_ESC){
        ed->mode = NORMAL_MODE;
    } else if (key == VIM_KEY_ENTER){
        command_run(ed);
        ed->mode = NORMAL_MODE;
    } else if (key == VIM_KEY_BACKSPACE){
        if (ed->command_len > 0){
            ed->command_len--;
            ed->command[ed->command_len] = '\0';
        } else {
            ed->mode = NORMAL_MODE;
        }
    } else if (key >= 32 && key <= 126 && ed->command_len < COMMAND_SIZE - 1){
        ed->command[ed->command_len] = (char)key;
        ed->command_len++;
        ed->command[ed->command_len] = '\0';
    }
}
