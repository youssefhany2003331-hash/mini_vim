#ifndef NORMAL_H
#define NORMAL_H

#include "editor.h"

void normal_key(Editor *ed, int key);
void move_left(Editor *ed);
void move_right(Editor *ed);
void move_up_down(Editor *ed, int step);
#endif
