#include "vim_io.h"
#include "editor.h"
#include "normal.h"
#include "insert.h"
#include "display.h"

// Gives every variable its starting value, then loads the file.
// Returns 1 if it worked, 0 if it failed.
int editor_init(Editor *ed, const char *file_name)
{
    // the cursor and the screen start at the top left
    ed->cursor_row = 0;
    ed->cursor_col = 0;
    ed->want_col = 0;
    ed->top_line = 0;
    ed->left_col = 0;

    // we start in Normal mode, with no message and no half typed dd
    ed->mode = NORMAL_MODE;
    ed->pending_d = 0;
    ed->pending_g = 0;
    ed->message[0] = '\0';
    ed->running = 0;

    // where the last change started (used by undo)
    ed->change_row = 0;
    ed->change_col = 0;

    // empty text and empty undo history
    buffer_init(&ed->buffer);
    undo_init(&ed->undo);

    // read the file into the buffer
    if (!buffer_load(&ed->buffer, file_name)) {
        return 0;
    }
    // remember the first text, so u can go back to it
    if (!undo_start(&ed->undo, &ed->buffer)) {
        return 0;
    }
    return 1;
}

// Frees all the memory before the program ends.
void editor_free(Editor *ed)
{
    undo_free(&ed->undo);
    buffer_free(&ed->buffer);
}

// Puts a text in the status bar.
void editor_set_message(Editor *ed, const char *text)
{
    snprintf(ed->message, MESSAGE_SIZE, "%s", text);
}

// The main loop: draw, read one key, do what the key means, repeat.
void editor_run(Editor *ed)
{
    int key;

    ed->running = 1;
    clear_screen();                             // only once, at the start
    while (ed->running) {
        // 1) show the text and the status bar
        display_draw(ed);

        // 2) wait for one key
        key = read_key();
        if (key == VIM_KEY_EOF) {
            break;                              // no more input
        }
        ed->message[0] = '\0';                  // remove the old message

        // 3) the meaning of the key depends on the mode
        if (ed->mode == NORMAL_MODE) {
            normal_key(ed, key);
        } else {
            insert_key(ed, key);
        }

        // 4) in Normal mode, save the change (if any) in the undo history.
        //    Nothing is saved during Insert mode, so one Insert session is one undo step.
        if (ed->mode == NORMAL_MODE && ed->buffer.changed) {
            ed->buffer.changed = 0;
            if (!undo_commit(&ed->undo, &ed->buffer, ed->change_row, ed->change_col)) {
                editor_set_message(ed, "Out of memory: this change cannot be undone");
            }
        }
    }
}
