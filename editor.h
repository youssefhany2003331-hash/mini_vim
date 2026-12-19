#ifndef EDITOR_H
#define EDITOR_H

#include "buffer.h"

#define MESSAGE_SIZE 128
#define COMMAND_SIZE 64

typedef enum {
    NORMAL_MODE,
    INSERT_MODE,
    COMMAND_MODE
} EditorMode;

typedef struct {
    Buffer buffer;
    int cursor_row;
    int cursor_col;
    int want_col;
    int top_line;
    EditorMode mode;
    int pending_key;
    char message[MESSAGE_SIZE];
    char command[COMMAND_SIZE];
    int command_len;
    int running;
} Editor;

int editor_init(Editor *ed, const char *file_name);
void editor_free(Editor *ed); 
void editor_run(Editor *ed); 
void editor_set_message(Editor *ed, const char *text);

#endif