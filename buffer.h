#ifndef BUFFER_H
#define BUFFER_H
typedef struct{
    char ** buffer_line;
    int line_num;
    char *file_name;
    int edited;
}Buffer;
void buffer_init(Buffer * buff);
int buffer_load(Buffer * buff,const char *file_name);
int buffer_save(Buffer *buff);
void buffer_free(Buffer *buff);
int buffer_insert_char(Buffer *buff, int line, int col, char c);
int buffer_delete_char(Buffer *buff, int line, int col);
int buffer_insert_line(Buffer *buff, int line, const char *text);
int buffer_delete_line(Buffer *buff, int line);
int buffer_split_line(Buffer *buff, int line, int col);
int buffer_join_lines(Buffer *buff, int line);
const char *buffer_get_line(const Buffer *buff, int line);
int buffer_line_length(const Buffer *buff, int line);
#endif