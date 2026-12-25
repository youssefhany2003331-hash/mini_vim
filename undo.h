#ifndef UNDO_H
#define UNDO_H

#include "buffer.h"

#define UNDO_MAX 100

typedef struct
{
    char **lines;
    int line_num;
    int empty;
    int cursor_row;
    int cursor_col;
} Snapshot;

typedef struct
{
    Snapshot states[UNDO_MAX + 1];
    int count;
    int current;
    int saved;
} UndoHistory;

void undo_init(UndoHistory *history);
int undo_start(UndoHistory *history, const Buffer *buff);
void undo_free(UndoHistory *history);
int undo_commit(UndoHistory *history, const Buffer *buff, int row, int col);
int undo_can_undo(const UndoHistory *history);
int undo_can_redo(const UndoHistory *history);
int undo_undo(UndoHistory *history, Buffer *buff, int *row, int *col);
int undo_redo(UndoHistory *history, Buffer *buff, int *row, int *col);
void undo_mark_saved(UndoHistory *history);

#endif
