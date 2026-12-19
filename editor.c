#include "vim_io.h"
#include "editor.h"
#include "buffer.h"
#include "insert.h"
#include "command.h"
#include "display.h"

static void move_right(Editor *ed){
    if(ed == NULL) return ;
    int len = buffer_line_length(&ed->buffer, ed->cursor_row);
    if(len == 0) return ;
    int last = len - 1;     
    if(ed->cursor_col < last){
        ed->cursor_col++;
        ed->want_col = ed->cursor_col;
    }
}
static void move_left(Editor *ed){
    if(ed == NULL) return ;
    if(ed->cursor_col > 0){
        ed->cursor_col--;
        ed->want_col = ed->cursor_col;
    }
}
static void move_up(Editor *ed){
    if (ed == NULL) return ;
    if(ed->cursor_row <=0) return ;
    ed->cursor_row--;
    int len = buffer_line_length(&ed->buffer, ed->cursor_row);
    if (len == 0)
        ed->cursor_col = 0;
    else if (ed->want_col > len - 1)
        ed->cursor_col = len - 1;
    else
        ed->cursor_col = ed->want_col;
}
static void move_down(Editor *ed){
    if (ed == NULL) return ;
    if(ed->cursor_row >= ed->buffer.line_num-1) return ;
    ed->cursor_row++;
    int len = buffer_line_length(&ed->buffer, ed->cursor_row);
    if (len == 0)
        ed->cursor_col = 0;
    else if (ed->want_col > len - 1)
        ed->cursor_col = len - 1;
    else
        ed->cursor_col = ed->want_col; 
}
static void normal_delete_char(Editor *ed){
    int len;
    buffer_delete_char(&ed->buffer, ed->cursor_row, ed->cursor_col);
    len = buffer_line_length(&ed->buffer, ed->cursor_row);
    if (ed->cursor_col >= len && ed->cursor_col > 0)
        ed->cursor_col--;
    ed->want_col = ed->cursor_col;
}
static void normal_delete_line(Editor *ed){
    const char *text;
    int col = 0;
    if (!buffer_delete_line(&ed->buffer, ed->cursor_row)) return;
    if (ed->cursor_row >= ed->buffer.line_num)
        ed->cursor_row = ed->buffer.line_num - 1;
    text = buffer_get_line(&ed->buffer, ed->cursor_row);
    while (text != NULL && text[col] == ' ') col++;
    if (col > 0 && text[col] == '\0') col--;
    ed->cursor_col = col;
    ed->want_col = ed->cursor_col;
}
static void normal_to_insert_same_line(Editor *ed){
    if (buffer_line_length(&ed->buffer, ed->cursor_row) > 0)
        ed->cursor_col++;
    ed->mode = INSERT_MODE;
}
static void normal_to_insert_under_line(Editor *ed){
    if (buffer_insert_line(&ed->buffer, ed->cursor_row + 1, "")) {
        ed->cursor_row++;
        ed->cursor_col = 0;
        ed->want_col = 0;
        ed->mode = INSERT_MODE;
    }
}
static void normal_to_insert_above_line(Editor *ed){
    if (buffer_insert_line(&ed->buffer, ed->cursor_row, "")) {
        ed->cursor_col = 0;
        ed->want_col = 0;
        ed->mode = INSERT_MODE;
    }
}
static void normal_key(Editor *ed, int key){
    if (key != 'd')
        ed->pending_key = 0;
    switch (key) {
        case ':':
            command_start(ed);
            break;
        case 'i':
            ed->mode = INSERT_MODE;
            break;
        case 'a':
            normal_to_insert_same_line(ed);
            break;
        case 'o':  
            normal_to_insert_under_line(ed);
            break;
        case 'O':
            normal_to_insert_above_line(ed);
            break;
        case 'x':    
            normal_delete_char(ed);
            break;
        case 'd':
            if (ed->pending_key == 'd'){
                ed->pending_key = 0;
                normal_delete_line(ed);
            }
            else {
                ed->pending_key = 'd';
            }
            break;
        case 'h':
            case VIM_KEY_LEFT:
                move_left(ed);
            break;
        case 'j':
            case VIM_KEY_DOWN:
                move_down(ed);
            break;
        case 'k':
            case VIM_KEY_UP:
                move_up(ed);
            break;
        case 'l':
            case VIM_KEY_RIGHT:
                move_right(ed);
            break;
        case 'u':
            break;
        case VIM_KEY_CTRL_R:
            break;
        default:
            break;
    }
}
void editor_run(Editor *ed){
    int key;
    ed->running = 1;
    while (ed->running){
        display_draw(ed);
        key = read_key();
        ed->message[0] = '\0';
        if (key == VIM_KEY_EOF)
            break;
        if(ed->mode == NORMAL_MODE){
            normal_key(ed, key);
        }
        else if(ed->mode == INSERT_MODE){
            insert_key(ed, key);
        }
        else if (ed->mode == COMMAND_MODE){
            command_key(ed, key);
        }
    }
}
int editor_init(Editor *ed, const char *file_name){
    if(ed == NULL || file_name == NULL) return 0;
    ed->cursor_row = 0;
    ed->cursor_col = 0;
    ed->want_col = 0;
    ed->top_line = 0;
    ed->mode = NORMAL_MODE;    
    ed->message[0] = '\0';
    ed->pending_key = 0;
    ed->command[0] = '\0';
    ed->command_len = 0;
    ed->running = 0;
    buffer_init(&ed->buffer);
    if(!buffer_load(&ed->buffer, file_name)) return 0;
    return 1;
}
void editor_free(Editor *ed){
    if(ed == NULL) return ;
    buffer_free(&ed->buffer);
}
void editor_set_message(Editor *ed, const char *text){
    if(ed == NULL || text == NULL) return ;
    int i = 0;
    while(text[i] != '\0' && i < MESSAGE_SIZE - 1){
        ed->message[i] = text[i];
        i++;
    }
    ed->message[i] = '\0';
}