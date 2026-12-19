#include <stdio.h>
#include "vim_io.h"
#include "display.h"

#define TEXT_ROWS (SCREEN_ROWS - 1)   

static const char *mode_name(EditorMode m) {
    switch (m) {
        case NORMAL_MODE:  return "NORMAL";
        case INSERT_MODE:  return "INSERT";
        case COMMAND_MODE: return "COMMAND";
    }
    return "?";
}


static void scroll_to_cursor(Editor *ed) {
    if (ed->cursor_row < ed->top_line)
        ed->top_line = ed->cursor_row;
    if (ed->cursor_row >= ed->top_line + TEXT_ROWS)
        ed->top_line = ed->cursor_row - TEXT_ROWS + 1;
    if (ed->top_line < 0) 
        ed->top_line = 0;
}

static void draw_text(const Editor *ed) {
    for (int i = 0; i < TEXT_ROWS; i++) {
        int line = ed->top_line + i;
        if (line < ed->buffer.line_num)
            printf("%.*s\n", SCREEN_COLS, buffer_get_line(&ed->buffer, line));
        else
            printf("~\n");
    }
}

static void draw_status(const Editor *ed) {
    const char *name = ed->buffer.file_name ? ed->buffer.file_name : "[No Name]";
    char status[512];
    snprintf(status, sizeof(status), "-- %s -- %s%s  %d,%d  %s",
             mode_name(ed->mode), name, ed->buffer.edited ? " [+]" : "",
             ed->cursor_row + 1, ed->cursor_col + 1, ed->message);
    if (ed->mode == COMMAND_MODE)
    snprintf(status, sizeof(status), ":%s", ed->command);
    printf("%.*s", SCREEN_COLS, status);   
}

void display_draw(Editor *ed) {
    int screen_row, screen_col;
    if (ed == NULL) return;

    scroll_to_cursor(ed);
    clear_screen();
    draw_text(ed);
    draw_status(ed);

    screen_row = ed->cursor_row - ed->top_line + 1;  
    screen_col = ed->cursor_col + 1;
    if (ed->mode == COMMAND_MODE){                                 // cursor goes after the typed command
        screen_row = SCREEN_ROWS;                                   // the status bar row
        screen_col = ed->command_len + 2;                           // colon + text + one
    }
    if (screen_col > SCREEN_COLS) screen_col = SCREEN_COLS;
    move_cursor(screen_row, screen_col);
    fflush(stdout);
}