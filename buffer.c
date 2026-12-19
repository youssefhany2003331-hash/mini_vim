#include <stdio.h>
#include <stdlib.h>
#include "buffer.h"
#include <string.h>
#define MAX_LINE 4096
static int append_line(Buffer *buff, const char *text, int len) {  //static mean it only fot internal usage only
    char *line = malloc(len + 1);
    if (line == NULL) return 0; 
    memcpy(line, text, len);
    line[len] = '\0';
    char **tmp = realloc(buff->buffer_line,(buff->line_num + 1)* sizeof(char *));
    if (tmp == NULL) {
        free(line);
        return 0;
    }
    buff->buffer_line = tmp;
    buff->buffer_line[buff->line_num ++] = line;
    return 1;
}
static int load_fail(Buffer *buff, FILE *f) {
    fclose(f);
    buffer_free(buff);
    return 0;
}
void buffer_init(Buffer * buff){
    if (buff==NULL) return ;
    buff-> buffer_line=NULL;
    buff->file_name=NULL;
    buff->edited=0;
    buff->line_num=0;
}
void buffer_free(Buffer *buff){
    if(buff==NULL) return ;   //to prevent segmentaion fault
    free(buff->file_name);
    for(int i=0;i<buff->line_num;i++){
        free(buff-> buffer_line[i]);
    }
    free(buff-> buffer_line);    
    buffer_init(buff);  //if we dont do this step buffer_line will have also the same address of memory
}
int buffer_load(Buffer *buff, const char *file_name) {
    if (buff == NULL || file_name == NULL) return 0;
    char *name_copy = malloc(strlen(file_name) + 1);
    if (name_copy == NULL) return 0;
    strcpy(name_copy, file_name);
    buffer_free(buff);
    buff->file_name = name_copy;
    FILE *pFile = fopen(buff->file_name, "r");
    if (pFile == NULL) {
        if (!append_line(buff, "", 0)) {
            buffer_free(buff);
            return 0;
        }
        return 1;
    }
    char tmp[MAX_LINE];
    while (fgets(tmp, sizeof(tmp), pFile) != NULL) {
        int len = strlen(tmp);
        if (len > 0 && tmp[len - 1] == '\n') {
            len--;                              /* drop the newline */
        } else if (len == MAX_LINE-1) {
            return load_fail(buff, pFile);      /* line too long: refuse */
        }
        if (!append_line(buff, tmp, len)) return load_fail(buff, pFile);
    }
    if (ferror(pFile)) return load_fail(buff, pFile);
    if (buff->line_num == 0 && !append_line(buff, "", 0))         // empty file: add one empty line
        return load_fail(buff, pFile);
    fclose(pFile);
    return 1;
}
int buffer_save(Buffer *buff) {
    if (buff == NULL || buff->file_name == NULL) return 0;
    FILE *pFile = fopen(buff->file_name, "wb");
    if (pFile == NULL) return 0;
    for (int i = 0; i < buff->line_num; i++) {
        if (fputs(buff->buffer_line[i], pFile) == EOF || fputc('\n', pFile) == EOF){
            fclose(pFile);
            return 0;                   /* write failed: keep edited flag */
        }
    }
    if (fclose(pFile) != 0) return 0;   /* buffered data is flushed here */
    buff->edited = 0;
    return 1;
}
int buffer_insert_char(Buffer *buff, int line, int col, char c){
    if (buff == NULL || line < 0 || line >= buff->line_num) return 0;
    int len = strlen(buff->buffer_line[line]);
    if (col < 0 || col > len || len >= MAX_LINE-3) return 0;
    char *tmp = realloc(buff->buffer_line[line], len + 2);
    if (tmp == NULL) return 0;
    buff->buffer_line[line] = tmp;
    for (int i = len;i >= col;i--) {
        buff->buffer_line[line][i+1] = buff->buffer_line[line][i];
}
    buff->buffer_line[line][col]=c;
    buff->edited = 1;
    return 1;
}
int buffer_delete_char(Buffer *buff, int line, int col){
    if (buff == NULL || line < 0 || line >= buff->line_num) return 0;
    int len = strlen(buff->buffer_line[line]);
    if (col < 0 || col >= len) return 0;
    char *tmp = buff->buffer_line[line];
    for (int i = col; i<len ;i++){
        tmp[i] = tmp[i+1];
    }
    tmp = realloc(buff->buffer_line[line],len);
    if (tmp != NULL) buff->buffer_line[line] = tmp;
    buff->edited = 1;
    return 1;
}
int buffer_insert_line(Buffer *buff, int line, const char *text){
    if (buff == NULL || text == NULL || line < 0 || line > buff->line_num) return 0;
    int len = strlen(text);
    if (len > MAX_LINE-3) return 0;                                  // text too long for one line
    char *new_line = malloc(len + 1);
    if (new_line == NULL) return 0;
    memcpy(new_line, text, len + 1);
    char **tmp = realloc(buff->buffer_line, (buff->line_num+1) * sizeof(char *));
    if(tmp == NULL){
        free(new_line);
        return 0;
    }
    for (int i = buff->line_num-1; i >= line; i--){
        tmp[i+1] = tmp[i];
    }
    tmp[line] = new_line;
    buff->line_num ++;
    buff->buffer_line = tmp;
    buff->edited = 1;
    return 1;
}
int buffer_delete_line(Buffer *buff, int line){
    if (buff == NULL || line < 0 || line > buff->line_num-1) return 0;
    if (buff->line_num == 1){
        buff->buffer_line[0][0] = '\0';
        buff->edited = 1;
        return 1;
    }
    free(buff->buffer_line[line]);
    for (int i = line; i < buff->line_num-1; i++){
        buff->buffer_line[i] = buff->buffer_line[i+1];
    }
    buff->line_num --;
    buff->edited = 1;
    return 1;
}
int buffer_split_line(Buffer *buff, int line, int col){
    if (buff == NULL || line < 0 || line >= buff->line_num) return 0;
    int len = strlen(buff->buffer_line[line]);
    if (col < 0 || col > len) return 0;
    if(!buffer_insert_line(buff, line+1, &buff->buffer_line[line][col])) return 0;
    buff->buffer_line[line][col] = '\0';
    return 1;
}
int buffer_join_lines(Buffer *buff, int line){
    if (buff == NULL || line < 0 || line >= buff->line_num-1) return 0;
    int len_a = strlen(buff->buffer_line[line]);
    int len_b = strlen(buff->buffer_line[line+1]);
    if(len_a + len_b > MAX_LINE-3) return 0;
    char *tmp = realloc(buff->buffer_line[line], len_a + len_b +1);
    if (tmp == NULL) return 0;
    memcpy(&tmp[len_a], buff->buffer_line[line+1],len_b+1 );
    buff->buffer_line[line] = tmp;
    if(!buffer_delete_line(buff, line+1)) return 0;
    return 1;
}
const char *buffer_get_line(const Buffer *buff, int line){
    if (buff == NULL || line < 0 || line >= buff->line_num) return NULL;
    return buff->buffer_line[line];
}

int buffer_line_length(const Buffer *buff, int line){ 
    const char *text = buffer_get_line(buff, line);
    if (text == NULL) return 0;
    int len = strlen(text);
    return len;
}
//Call buffer_init once before the first buffer_load
// any function return 1 on success, 0 on failure