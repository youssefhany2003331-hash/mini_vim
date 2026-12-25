#include "vim_io.h"
#include "insert.h"
static void insert_char(Editor *ed, int key){
    if(key < 32 || key > 126) return ;
    int p = buffer_insert_char(&ed->buffer, ed->cursor_row, ed->cursor_col, (char)key);
    if(p == 0){
        editor_set_message(ed, "insert failed:the line is too long");
        return ;
    }
    ed->cursor_col++;
    ed->want_col = ed->cursor_col;
}
static void click_enter(Editor *ed){
    int p = buffer_split_line(&ed->buffer, ed->cursor_row, ed->cursor_col);
    if(p == 0) return ;
    ed->cursor_row++;
    ed->cursor_col = 0;
    ed->want_col = 0;
}
static void backspace(Editor *ed){
    if(ed->cursor_col > 0){
        int p = buffer_delete_char(&ed->buffer, ed->cursor_row,ed->cursor_col-1);
        if(p == 0) return ;
        ed->cursor_col--;
    }
    else if(ed->cursor_row > 0){
        int len = buffer_line_length(&ed->buffer, ed->cursor_row - 1);
        int p = buffer_join_lines(&ed->buffer, ed->cursor_row-1);
        if(p == 0){
            editor_set_message(ed, "joining the lines failed:the line will be too long");
            return ;
        }
        ed->cursor_row--;
        ed->cursor_col = len;
    }
    else return ;
    ed->want_col = ed->cursor_col;
}
static void click_escape(Editor *ed){
    ed->mode = NORMAL_MODE;
    if (ed->cursor_col > 0) ed->cursor_col--;
    ed->want_col = ed->cursor_col;
}
static void move_right(Editor *ed){
    if(ed->cursor_col < buffer_line_length(&ed->buffer, ed->cursor_row)){
            ed->cursor_col++;
            ed->want_col = ed->cursor_col;
    }
}
static void move_left(Editor *ed){
    if(ed->cursor_col > 0){
            ed->cursor_col--;
            ed->want_col = ed->cursor_col;
    }
}
static void move_up(Editor *ed){
    if(ed->cursor_row > 0){
        ed->cursor_row--;
        int len = buffer_line_length(&ed->buffer, ed->cursor_row);
        ed->cursor_col = ed->want_col;
        if(ed->cursor_col > len) ed->cursor_col = len;
    }
}
static void move_down(Editor *ed){
    if(ed->cursor_row < ed->buffer.line_num-1){
            ed->cursor_row++;
            int len = buffer_line_length(&ed->buffer, ed->cursor_row);
            ed->cursor_col = ed->want_col;
            if(ed->cursor_col > len)ed->cursor_col = len;
    }
}
void insert_key(Editor *ed, int key){
    if(key == VIM_KEY_ESC) click_escape(ed);
    else if(key == VIM_KEY_ENTER) click_enter(ed);
    else if(key == VIM_KEY_BACKSPACE) backspace(ed);
    else if(key == VIM_KEY_LEFT) move_left(ed);
    else if(key == VIM_KEY_RIGHT) move_right(ed);
    else if(key == VIM_KEY_UP) move_up(ed);
    else if(key == VIM_KEY_DOWN) move_down(ed);
    else insert_char(ed, key);   
}