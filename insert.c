#include "vim_io.h"
#include "insert.h"
#include "buffer.h"
static void insert_char(Editor *ed, int key){
    if(ed == NULL || key < 32 || key > 126) return ;
    if(!buffer_insert_char(&ed->buffer, ed->cursor_row, ed->cursor_col, (char)key)) return ;
    ed->cursor_col++;
    ed->want_col = ed->cursor_col;
}
static void insert_enter(Editor *ed){
    if(ed == NULL) return ;
    if(!buffer_split_line(&ed->buffer, ed->cursor_row, ed->cursor_col)) return ;
    ed->cursor_row++;
    ed->cursor_col = 0;
    ed->want_col = 0;
}
static void insert_backspace(Editor *ed){
    if(ed == NULL) return ;
    if(ed->cursor_col > 0){
        if(!buffer_delete_char(&ed->buffer, ed->cursor_row,ed->cursor_col-1)) return ;
        ed->cursor_col--;
}
    else if(ed->cursor_row > 0){
        int len = buffer_line_length(&ed->buffer, ed->cursor_row - 1);
        if(!buffer_join_lines(&ed->buffer, ed->cursor_row-1)) return ;
        ed->cursor_row--;
        ed->cursor_col = len;
    }
    else return ;
    ed->want_col = ed->cursor_col;
}
void insert_key(Editor *ed, int key){
    if(ed == NULL) return ;
    if(key == VIM_KEY_ESC){
        ed->mode = NORMAL_MODE;
        if(ed->cursor_col > 0) ed->cursor_col--;
        ed->want_col = ed->cursor_col;
    }
    else if(key == VIM_KEY_ENTER) insert_enter(ed);
    else if(key == VIM_KEY_BACKSPACE) insert_backspace(ed);
    else if(key == VIM_KEY_LEFT){
        if(ed->cursor_col > 0){
            ed->cursor_col--;
            ed->want_col = ed->cursor_col;
        }
    }
    else if(key == VIM_KEY_RIGHT){
        if(ed->cursor_col < buffer_line_length(&ed->buffer, ed->cursor_row)){
            ed->cursor_col++;
            ed->want_col = ed->cursor_col;
        }
    }
    else if(key == VIM_KEY_UP || key == VIM_KEY_DOWN){
        int row = ed->cursor_row + (key == VIM_KEY_UP ? -1 : 1);
        if(row >= 0 && row < ed->buffer.line_num){
            int len = buffer_line_length(&ed->buffer, row);
            ed->cursor_row = row;
            ed->cursor_col = ed->want_col < len ? ed->want_col : len;
        }
    }
    else insert_char(ed, key);   
}