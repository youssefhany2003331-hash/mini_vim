#ifndef EDITOR_H
#define EDITOR_H

#include "buffer.h"
#include "undo.h"

#define MESSAGE_SIZE 128       // max length of the status bar message

typedef enum {
    NORMAL_MODE,
    INSERT_MODE
} EditorMode;

typedef struct {
    Buffer buffer;             // the text, the file name and the edited flag
    UndoHistory undo;          // the history used by u and Ctrl-R
    int cursor_row;            // line of the cursor, starts from 0
    int cursor_col;            // column of the cursor, starts from 0
    int want_col;              // the column we try to keep when moving up and down
    int top_line;              // first line shown on the screen
    int left_col;              // first column shown on the screen
    EditorMode mode;
    int pending_d;             // 1 after the first d of dd
    int pending_g;
    int change_row;            // cursor row when the current change started
    int change_col;            // cursor column when the current change started
    char message[MESSAGE_SIZE];// text shown in the status bar
    int running;               // 1 while the editor is running
} Editor;

int editor_init(Editor *ed, const char *file_name);
void editor_free(Editor *ed);
void editor_run(Editor *ed);
void editor_set_message(Editor *ed, const char *text);

#endif
