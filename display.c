#include <stdio.h>
#include <string.h>
#include "vim_io.h"
#include "display.h"

#define TEXT_ROWS (SCREEN_ROWS - 1)             // the last row is the status bar

// Moves the window over the text so the cursor is always inside it.
static void scroll_to_cursor(Editor *ed)
{
    if (ed->cursor_row < ed->top_line) {
        ed->top_line = ed->cursor_row;
    }
    if (ed->cursor_row >= ed->top_line + TEXT_ROWS) {
        ed->top_line = ed->cursor_row - TEXT_ROWS + 1;
    }
    if (ed->cursor_col < ed->left_col) {
        ed->left_col = ed->cursor_col;
    }
    if (ed->cursor_col >= ed->left_col + SCREEN_COLS) {
        ed->left_col = ed->cursor_col - SCREEN_COLS + 1;
    }
}

static void draw_text(const Editor *ed)
{
    const char *text;
    int row;
    int line;

    for (row = 0; row < TEXT_ROWS; row++) {
        line = ed->top_line + row;
        if (line < ed->buffer.line_num) {
            text = buffer_get_line(&ed->buffer, line);
            if (ed->left_col < (int)strlen(text)) {
                text = text + ed->left_col;     // skip the part left of the screen
            } else {
                text = "";
            }
        } else {
            text = "~";
        }
        // the spaces added up to SCREEN_COLS erase the old text on this row
        printf("%-*.*s\n", SCREEN_COLS, SCREEN_COLS, text);
    }
}

static void draw_status(const Editor *ed)
{
    char status[256];
    const char *mode = (ed->mode == NORMAL_MODE) ? "NORMAL" : "INSERT";

    // the message comes before the file name, so a long name cannot hide it
    snprintf(status, sizeof(status), "-- %s --  %d,%d  %s  %s%s",
             mode, ed->cursor_row + 1, ed->cursor_col + 1, ed->message,
             ed->buffer.file_name, ed->buffer.edited ? " [+]" : "");
    printf("%-*.*s", SCREEN_COLS, SCREEN_COLS, status);
}

void display_draw(Editor *ed)
{
    scroll_to_cursor(ed);
    move_cursor(1, 1);                          // draw over the old screen (no flicker)
    draw_text(ed);
    draw_status(ed);
    move_cursor(ed->cursor_row - ed->top_line + 1, ed->cursor_col - ed->left_col + 1);
    fflush(stdout);
}
