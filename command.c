#include <string.h>
#include "editor.h"
#include "vim_io.h"
#include "command.h"
#include "buffer.h"

static void command_run(Editor *ed){
    if(ed == NULL) return ;
    while (ed->command_len > 0 && ed->command[ed->command_len - 1] == ' '){
        ed->command_len--;
        ed->command[ed->command_len] = '\0';
    }
    if (ed->command_len == 0) return ;
    if (strcmp(ed->command, "w") == 0){
        if (buffer_save(&ed->buffer) == 1) editor_set_message(ed, "written");
        else editor_set_message(ed, "cannot write the file");
    } 
    else if (strcmp(ed->command, "q") == 0){
        if (ed->buffer.edited == 1) editor_set_message(ed, "unsaved changes (use :q! to quit)");
        else ed->running = 0;
    } 
    else if (strcmp(ed->command, "wq") == 0){
        if (buffer_save(&ed->buffer) == 1) ed->running = 0;
        else editor_set_message(ed, "cannot write the file");
    }
    else if (strcmp(ed->command, "q!") == 0){
        ed->running = 0;
    }
    else editor_set_message(ed, "unknown command");
}
void command_start(Editor *ed){
    if(ed == NULL) return ;
    ed->mode = COMMAND_MODE;
    ed->command_len = 0;
    ed->command[0] = '\0';
}
void command_key(Editor *ed, int key){
    if(ed == NULL) return ;
    if(key == VIM_KEY_ESC) ed->mode = NORMAL_MODE;
    else if(key == VIM_KEY_ENTER){
        command_run(ed);
        ed->mode = NORMAL_MODE;
    }
    else if(key == VIM_KEY_BACKSPACE){
        if (ed->command_len > 0){
            ed->command_len--;
            ed->command[ed->command_len] = '\0';
        }
        else {
            ed->mode = NORMAL_MODE;      
        }
    }
    else if(key >= 32 && key <= 126 && ed->command_len < COMMAND_SIZE - 1){
    ed->command[ed->command_len] = (char)key;
    ed->command_len++;
    ed->command[ed->command_len] = '\0';
    }
}