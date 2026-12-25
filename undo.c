#include <stdlib.h>
#include <string.h>
#include "undo.h"

static void free_lines(char **lines, int count)
{
    int i;
    for (i = 0; i < count; i++)
    {
        free(lines[i]);
    }
    free(lines);
}

static char **copy_lines(char **lines, int count)
{
    char **copy;
    int i;

    copy = malloc(count * sizeof(char *));
    if (copy == NULL)
    {
        return NULL;
    }
    for (i = 0; i < count; i++)
    {
        copy[i] = malloc(strlen(lines[i]) + 1);
        if (copy[i] == NULL)
        {
            free_lines(copy, i);
            return NULL;
        }
        strcpy(copy[i], lines[i]);
    }
    return copy;
}

static void fill_snapshot(Snapshot *snap, char **lines, const Buffer *buff, int row, int col)
{
    snap->lines = lines;
    snap->line_num = buff->line_num;
    snap->empty = buff->empty;
    snap->cursor_row = row;
    snap->cursor_col = col;
}

static void drop_oldest(UndoHistory *history)
{
    int i;

    free_lines(history->states[0].lines, history->states[0].line_num);
    for (i = 1; i < history->count; i++)
    {
        history->states[i - 1] = history->states[i];
    }
    history->count--;
    history->current--;
    if (history->saved >= 0)
    {
        history->saved--;
    }
}

static int restore_snapshot(UndoHistory *history, Buffer *buff, int index)
{
    Snapshot *snap = &history->states[index];
    char **copy = copy_lines(snap->lines, snap->line_num);

    if (copy == NULL)
    {
        return 0;
    }
    free_lines(buff->buffer_line, buff->line_num);
    buff->buffer_line = copy;
    buff->line_num = snap->line_num;
    buff->empty = snap->empty;
    history->current = index;
    buff->edited = (history->current != history->saved);
    return 1;
}

void undo_init(UndoHistory *history)
{
    history->count = 0;
    history->current = 0;
    history->saved = -1;
}

int undo_start(UndoHistory *history, const Buffer *buff)
{
    char **copy = copy_lines(buff->buffer_line, buff->line_num);

    if (copy == NULL)
    {
        return 0;
    }
    fill_snapshot(&history->states[0], copy, buff, 0, 0);
    history->count = 1;
    history->current = 0;
    history->saved = 0;
    return 1;
}

void undo_free(UndoHistory *history)
{
    int i;
    for (i = 0; i < history->count; i++)
    {
        free_lines(history->states[i].lines, history->states[i].line_num);
    }
    undo_init(history);
}

int undo_commit(UndoHistory *history, const Buffer *buff, int row, int col)
{
    char **copy;
    int i;

    copy = copy_lines(buff->buffer_line, buff->line_num);
    if (copy == NULL)
    {
        return 0;
    }

    for (i = history->current + 1; i < history->count; i++)
    {
        free_lines(history->states[i].lines, history->states[i].line_num);
    }
    history->count = history->current + 1;
    if (history->saved > history->current)
    {
        history->saved = -1;
    }
    if (history->count == UNDO_MAX + 1)
    {
        drop_oldest(history);
    }
    fill_snapshot(&history->states[history->count], copy, buff, row, col);
    history->count++;
    history->current = history->count - 1;
    return 1;
}

int undo_can_undo(const UndoHistory *history)
{
    return history->current > 0;
}

int undo_can_redo(const UndoHistory *history)
{
    return history->current < history->count - 1;
}

int undo_undo(UndoHistory *history, Buffer *buff, int *row, int *col)
{
    int old = history->current;

    if (!undo_can_undo(history) || !restore_snapshot(history, buff, old - 1))
    {
        return 0;
    }
    *row = history->states[old].cursor_row;
    *col = history->states[old].cursor_col;
    return 1;
}
int undo_redo(UndoHistory *history, Buffer *buff, int *row, int *col)
{
    int next = history->current + 1;

    if (!undo_can_redo(history) || !restore_snapshot(history, buff, next))
    {
        return 0;
    }
    *row = history->states[next].cursor_row;
    *col = history->states[next].cursor_col;
    return 1;
}

void undo_mark_saved(UndoHistory *history)
{
    history->saved = history->current;
}
