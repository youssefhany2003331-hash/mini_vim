#ifndef BUFFER_H
#define BUFFER_H
#define MAX_LINE 1001
typedef struct {
    char **buffer_line;
    int line_num;
    const char *file_name;
    int edited;
    int empty;
    int changed;
} Buffer;
void buffer_init(Buffer *buff);
void buffer_free(Buffer *buff);
int buffer_insert_char(Buffer *buff, int line, int col, char c);
int buffer_delete_char(Buffer *buff, int line, int col);
int buffer_insert_line(Buffer *buff, int line, char *text);
int buffer_delete_line(Buffer *buff, int line);
int buffer_load(Buffer *buff, const char *file_name);
int buffer_save(Buffer *buff);
int buffer_split_line(Buffer *buff, int line, int col);
int buffer_join_lines(Buffer *buff, int line);
char *buffer_get_line(const Buffer *buff, int line);
int buffer_line_length(const Buffer *buff, int line);
#endif