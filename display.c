#include <stdio.h>
#include "vim_io.h"
#include "display.h"

#define TEXT_ROWS (SCREEN_ROWS - 1)   

static const char *mode_name(Mode m) {
    switch (m) {
        case MODE_NORMAL:  return "NORMAL";
        case MODE_INSERT:  return "INSERT";
        case MODE_COMMAND: return "COMMAND";
    }
    return "?";
}


static void scroll_to_cursor(Editor *e) {
    if (e->row < e->top)
        e->top = e->row;
    if (e->row >= e->top + TEXT_ROWS)
        e->top = e->row - TEXT_ROWS + 1;
    if (e->top < 0)
        e->top = 0;
}

static void draw_text(const Editor *e) {
    for (int i = 0; i < TEXT_ROWS; i++) {
        int line = e->top + i;
        if (line < e->buf.line_num)
            printf("%.*s\n", SCREEN_COLS, buffer_get_line(&e->buf, line));
        else
            printf("~\n");
    }
}

static void draw_status(const Editor *e) {
    const char *name = e->buf.file_name ? e->buf.file_name : "[No Name]";
    char status[512];
    snprintf(status, sizeof(status), "-- %s -- %s%s  %d,%d  %s",
             mode_name(e->mode), name, e->buf.edited ? " [+]" : "",
             e->row + 1, e->col + 1, e->message);
    printf("%.*s", SCREEN_COLS, status);   
}

void display_draw(Editor *e) {
    int screen_row, screen_col;
    if (e == NULL) return;

    scroll_to_cursor(e);
    clear_screen();
    draw_text(e);
    draw_status(e);

    screen_row = e->row - e->top + 1;  
    screen_col = e->col + 1;
    if (screen_col > SCREEN_COLS) screen_col = SCREEN_COLS;
    move_cursor(screen_row, screen_col);
    fflush(stdout);
}