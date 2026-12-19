<<<<<<< HEAD
=======
#ifndef EDITOR_H
#define EDITOR_H

#include "buffer.h"

typedef enum {
    MODE_NORMAL,
    MODE_INSERT,
    MODE_COMMAND
} Mode;

typedef struct {
    Buffer buf;            
    Mode   mode;          
    int    row;            
    int    col;           
    int    top;            
    int    running;   
    char   message[128];   
} Editor;

void editor_init(Editor *e);
void editor_free(Editor *e);
void editor_set_message(Editor *e, const char *msg);

#endif
>>>>>>> e6953b36e2e9136f0166cf519ae23e89096c27f8
