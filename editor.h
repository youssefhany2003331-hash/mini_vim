#ifndef EDITOR_H
#define EDITOR_H

#include "buffer.h"                 // the text storage module

#define MESSAGE_SIZE 128            // max length of the status bar message
#define COMMAND_SIZE 64             // max length of a command after the colon

typedef enum {
    NORMAL_MODE,                    // moving and deleting
    INSERT_MODE,                    // typing text
    COMMAND_MODE                    // typing a : command
} EditorMode;

typedef struct {
    Buffer buffer;                  // the text, the file name and the edited flag
    int cursor_row;                 // line of the cursor, starts from 0
    int cursor_col;                 // column of the cursor, starts from 0
    int want_col;                   // column the user wants when moving up and down
    int top_line;                   // first line shown on the screen
    EditorMode mode;                // current mode
    int pending_key;                // first key of a two-key command, 0 if none (for dd)
    char message[MESSAGE_SIZE];     // text shown in the status bar
    char command[COMMAND_SIZE];     // text typed after the colon
    int command_len;                // how many characters are in it
    int running;                    // 1 while the editor is running
} Editor;

int editor_init(Editor *ed, const char *file_name);          // prepares the editor and loads the file
void editor_free(Editor *ed);                                // frees everything
void editor_run(Editor *ed);                                 // main loop
void editor_set_message(Editor *ed, const char *text);       // sets the status bar message

#endif