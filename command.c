#include <stdio.h>
#include <string.h>
#include "vim_io.h"
#include "command.h"
#include "display.h"
static int save_file(Editor *ed){
    int p = buffer_save(&ed->buffer);
    if (p == 0){
        editor_set_message(ed, "E212: Can't write the file");
        return 0;
    }
    undo_mark_saved(&ed->undo);
    snprintf(ed->message, MESSAGE_SIZE, "\"%s\" %dL written",ed->buffer.file_name, ed->buffer.line_num);
    return 1;
}
static void command_run(Editor *ed, const char *text){
    if (strcmp(text, "w") == 0){
        save_file(ed);
    }
    else if (strcmp(text, "q") == 0){
        if (ed->buffer.edited == 1){
            editor_set_message(ed, "E37: No write since last change (add ! to override)");
        }
        else ed->running = 0;
    }
    else if (strcmp(text, "wq") == 0){
        if (save_file(ed) == 1) ed->running = 0;
    }
    else if (strcmp(text, "q!") == 0) ed->running = 0;
    else if (text[0] != '\0'){
        snprintf(ed->message, MESSAGE_SIZE, "E492: Not an editor command: %s", text);
    }
}
void command_prompt(Editor *ed){
    char text[COMMAND_SIZE];
    int len = 0;
    move_cursor(SCREEN_ROWS, 1);
    putchar(':');
    for (int i = 1; i < SCREEN_COLS; i++){
        putchar(' ');
    }
    move_cursor(SCREEN_ROWS, 2);
    fflush(stdout);
    while(1){
        int key = read_key();
        if (key == VIM_KEY_EOF){
            ed->running = 0;
            return;
        }
        if (key == VIM_KEY_ESC){
            ed->message[0] = '\0';
            return;
        }
        if (key == VIM_KEY_ENTER){
            break;
        }
        if (key == VIM_KEY_BACKSPACE){
            if (len > 0){
                len--;
                move_cursor(SCREEN_ROWS, len + 2);
                putchar(' ');
                move_cursor(SCREEN_ROWS, len + 2);
                fflush(stdout);
            }
            else{
                ed->message[0] = '\0';
                return;
            }
        }
        else if (key >= 32 && key <= 126 && len < COMMAND_SIZE - 1){
            text[len++] = (char)key;
            putchar(key);
            fflush(stdout);
        }
    }
    text[len] = '\0';
    command_run(ed, text);
}