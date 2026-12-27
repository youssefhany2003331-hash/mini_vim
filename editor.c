#include "vim_io.h"
#include "editor.h"
#include "normal.h"
#include "insert.h"
#include "display.h"
int editor_init(Editor *ed, const char *file_name)
{
    ed->cursor_row = 0;
    ed->cursor_col = 0;
    ed->want_col = 0;
    ed->top_line = 0;
    ed->left_col = 0;
    ed->mode = NORMAL_MODE;
    ed->pending_d = 0;
    ed->pending_g = 0;
    ed->message[0] = '\0';
    ed->running = 0;
    ed->change_row = 0;
    ed->change_col = 0;
    buffer_init(&ed->buffer);
    undo_init(&ed->undo);
    if (!buffer_load(&ed->buffer, file_name)) {
        return 0;
    }
    if (!undo_start(&ed->undo, &ed->buffer)) {
        return 0;
    }
    return 1;
}
void editor_free(Editor *ed)
{
    undo_free(&ed->undo);
    buffer_free(&ed->buffer);
}
void editor_set_message(Editor *ed, const char *text)
{
    snprintf(ed->message, MESSAGE_SIZE, "%s", text);
}
void editor_run(Editor *ed)
{
    int key;
    ed->running = 1;
    clear_screen();                          
    while (ed->running) {
        display_draw(ed);
        key = read_key();
        if (key == VIM_KEY_EOF) {
            break;                              
        }
        ed->message[0] = '\0';                 
        if (ed->mode == NORMAL_MODE) {
            normal_key(ed, key);
        } else {
            insert_key(ed, key);
        }
        if (ed->mode == NORMAL_MODE && ed->buffer.changed) {
            ed->buffer.changed = 0;
            if (!undo_commit(&ed->undo, &ed->buffer, ed->change_row, ed->change_col)) {
                editor_set_message(ed, "Out of memory: this change cannot be undone");
            }
        }
    }
}
