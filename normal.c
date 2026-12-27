#include "vim_io.h"
#include "normal.h"
#include "command.h"

// Remembers where the cursor is now, because a change starts here.
static void remember_change_start(Editor *ed)
{
    ed->change_row = ed->cursor_row;
    ed->change_col = ed->cursor_col;
}

// In Normal mode the cursor must stand on a character (or column 0 of an empty line).
static void keep_col_inside_line(Editor *ed)
{
    int length = buffer_line_length(&ed->buffer, ed->cursor_row);

    if (ed->cursor_col > length - 1)
    {
        ed->cursor_col = length - 1;
    }
    if (ed->cursor_col < 0)
    {
        ed->cursor_col = 0;
    }
}

void move_left(Editor *ed)
{
    if (ed->cursor_col > 0)
    {
        ed->cursor_col--;
        ed->want_col = ed->cursor_col;
    }
}

void move_right(Editor *ed)
{
    int length = buffer_line_length(&ed->buffer, ed->cursor_row);

    if (ed->cursor_col < length - 1)
    {
        ed->cursor_col++;
        ed->want_col = ed->cursor_col;
    }
}

// step is 1 to go down and -1 to go up.
void move_up_down(Editor *ed, int step)
{
    int row = ed->cursor_row + step;

    if (row < 0 || row >= ed->buffer.line_num)
    {
        return;
    }
    ed->cursor_row = row;
    ed->cursor_col = ed->want_col; // try to keep the old column
    keep_col_inside_line(ed);
}

static void delete_char(Editor *ed)
{
    remember_change_start(ed);
    if (buffer_line_length(&ed->buffer, ed->cursor_row) == 0)
    {
        ed->buffer.changed = 1; // Vim counts x on an empty line for u
    }
    buffer_delete_char(&ed->buffer, ed->cursor_row, ed->cursor_col);
    keep_col_inside_line(ed);
    ed->want_col = ed->cursor_col;
}

// Column of the first character that is not a space (the last column if the line is all spaces).
static int first_non_space_col(const Editor *ed, int row)
{
    const char *text = buffer_get_line(&ed->buffer, row);
    int col = 0;

    while (text[col] == ' ')
    {
        col++;
    }
    if (col > 0 && text[col] == '\0')
    {
        col--;
    }
    return col;
}

static void delete_line(Editor *ed)
{
    remember_change_start(ed);

    if (first_non_space_col(ed, ed->cursor_row) < ed->change_col)
    {
        ed->change_col = first_non_space_col(ed, ed->cursor_row);
    }
    buffer_delete_line(&ed->buffer, ed->cursor_row);
    if (ed->cursor_row >= ed->buffer.line_num)
    {
        ed->cursor_row = ed->buffer.line_num - 1;
    }
    ed->cursor_col = first_non_space_col(ed, ed->cursor_row);
    ed->want_col = ed->cursor_col;
}

static void insert_before_cursor(Editor *ed) // i
{
    remember_change_start(ed);
    ed->mode = INSERT_MODE;
}

static void insert_after_cursor(Editor *ed) // a
{
    if (buffer_line_length(&ed->buffer, ed->cursor_row) > 0)
    {
        ed->cursor_col++;
    }
    ed->want_col = ed->cursor_col;
    remember_change_start(ed);
    ed->mode = INSERT_MODE;
}

static void open_line_below(Editor *ed) // o
{
    remember_change_start(ed);
    if (!buffer_insert_line(&ed->buffer, ed->cursor_row + 1, ""))
    {
        editor_set_message(ed, "Out of memory");
        return;
    }
    ed->cursor_row++;
    ed->cursor_col = 0;
    ed->want_col = 0;
    ed->mode = INSERT_MODE;
}

static void open_line_above(Editor *ed) // O
{
    remember_change_start(ed);
    if (!buffer_insert_line(&ed->buffer, ed->cursor_row, ""))
    {
        editor_set_message(ed, "Out of memory");
        return;
    }
    ed->cursor_col = 0;
    ed->want_col = 0;
    ed->mode = INSERT_MODE;
}

static void fix_cursor_after_undo(Editor *ed)
{
    if (ed->cursor_row >= ed->buffer.line_num)
    {
        ed->cursor_row = ed->buffer.line_num - 1;
        ed->cursor_col = first_non_space_col(ed, ed->cursor_row);
    }
    keep_col_inside_line(ed);
    ed->want_col = ed->cursor_col;
}

static void undo(Editor *ed) // u
{
    if (!undo_can_undo(&ed->undo))
    {
        editor_set_message(ed, "Already at oldest change");
        ed->want_col = ed->cursor_col; // like Vim, j and k keep this column
    }
    else if (!undo_undo(&ed->undo, &ed->buffer, &ed->cursor_row, &ed->cursor_col))
    {
        editor_set_message(ed, "Out of memory: cannot undo");
    }
    else
    {
        fix_cursor_after_undo(ed);
    }
}

static void redo(Editor *ed) // Ctrl-R
{
    if (!undo_can_redo(&ed->undo))
    {
        editor_set_message(ed, "Already at newest change");
        ed->want_col = ed->cursor_col; // like Vim, j and k keep this column
    }
    else if (!undo_redo(&ed->undo, &ed->buffer, &ed->cursor_row, &ed->cursor_col))
    {
        editor_set_message(ed, "Out of memory: cannot redo");
    }
    else
    {
        fix_cursor_after_undo(ed);
    }
}

void normal_key(Editor *ed, int key)
{
    if (ed->pending_d)
    {
        ed->pending_d = 0;
        if (key == 'd')
        {
            delete_line(ed);
        }
        return;
    }
    if (ed->pending_g)
    {
        ed->pending_g = 0;
        if (key == 'g')
        {
            ed->cursor_row = 0;
            ed->cursor_col = first_non_space_col(ed, 0);
            ed->want_col = ed->cursor_col;
        }
        return;
    }

    switch (key)
    {
    case VIM_KEY_LEFT:
    case 'h':
        move_left(ed);
        break;
    case VIM_KEY_DOWN:
    case 'j':
        move_up_down(ed, 1);
        break;
    case VIM_KEY_UP:
    case 'k':
        move_up_down(ed, -1);
        break;
    case VIM_KEY_RIGHT:
    case 'l':
        move_right(ed);
        break;
    case 'x':
        delete_char(ed);
        break;
    case 'd':
        ed->pending_d = 1;
        break;
    case 'g':
        ed->pending_g = 1;
        break;
    case 'i':
        insert_before_cursor(ed);
        break;
    case 'a':
        insert_after_cursor(ed);
        break;
    case 'o':
        open_line_below(ed);
        break;
    case 'O':
        open_line_above(ed);
        break;
    case 'u':
        undo(ed);
        break;
    case VIM_KEY_CTRL_R:
        redo(ed);
        break;
    case '0':
        ed->cursor_col = 0;
        ed->want_col = 0;
        break;
    case '$':
        ed->cursor_col = buffer_line_length(&ed->buffer, ed->cursor_row);
        keep_col_inside_line(ed);
        ed->want_col = 100000;
        break;
    case 'A':
        ed->cursor_col = buffer_line_length(&ed->buffer, ed->cursor_row);
        ed->want_col = ed->cursor_col;
        insert_before_cursor(ed);
        break;
    case 'G':
        ed->cursor_row = ed->buffer.line_num - 1;
        ed->cursor_col = first_non_space_col(ed, ed->cursor_row);
        ed->want_col = ed->cursor_col;
        break;
    case 'I':
        ed->cursor_col = first_non_space_col(ed, ed->cursor_row);
        ed->want_col = ed->cursor_col;
        insert_before_cursor(ed);
        break;
    case ':':
        command_prompt(ed);
        break;
    default:
        break; // any other key is ignored
    }
}
