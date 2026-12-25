#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "buffer.h"
void buffer_init(Buffer *buff){
    buff->buffer_line = NULL;
    buff->file_name = NULL;
    buff->edited = 0;
    buff->line_num = 0;
    buff->empty = 0;
    buff->changed = 0;
}
void buffer_free(Buffer *buff){
    for(int i = 0; i < buff->line_num; i++) free(buff->buffer_line[i]);
    free(buff->buffer_line);
    buffer_init(buff);
}
int buffer_insert_char(Buffer *buff, int line, int col, char c){
    int len = strlen(buff->buffer_line[line]);
    if(len >= MAX_LINE-1) return 0;
    char *tmp = realloc(buff->buffer_line[line], len + 2);
    if(tmp == NULL) return 0;
    buff->buffer_line[line] = tmp;
    for(int i = len; i >= col; i--) buff->buffer_line[line][i+1] = buff->buffer_line[line][i];
    buff->buffer_line[line][col] = c;
    buff->edited = 1;
    buff->changed = 1;
    buff->empty = 0;
    return 1;
}
int buffer_delete_char(Buffer *buff, int line, int col){
    int len = strlen(buff->buffer_line[line]);
    if(col >= len) return 0;
    char *tmp = buff->buffer_line[line];
    for(int i = col; i < len; i++) tmp[i] = tmp[i+1];
    buff->edited = 1;
    buff->changed = 1;
    return 1;
}
int buffer_insert_line(Buffer *buff, int line, char *text){
    int len = strlen(text);
    if(len > MAX_LINE-1) return 0;
    char *new_line = malloc(len + 1);
    if(new_line == NULL) return 0;
    strcpy(new_line, text);
    char **tmp = realloc(buff->buffer_line, (buff->line_num+1) * sizeof(char *));
    if(tmp == NULL){
        free(new_line);
        return 0;
    }
    for(int i = buff->line_num-1; i >= line; i--) tmp[i+1] = tmp[i];
    tmp[line] = new_line;
    buff->line_num++;
    buff->buffer_line = tmp;
    buff->edited = 1;
    buff->changed = 1;
    buff->empty = 0;
    return 1;
}
int buffer_delete_line(Buffer *buff, int line){
    if(buff->empty == 1){
        buff->changed = 1;
        return 1;
    }
    if(buff->line_num == 1){
        buff->buffer_line[0][0] = '\0';
        buff->empty = 1;
        buff->edited = 1;
        buff->changed = 1;
        return 1;
    }
    free(buff->buffer_line[line]);
    for(int i = line; i < buff->line_num-1; i++) buff->buffer_line[i] = buff->buffer_line[i+1];
    buff->line_num--;
    buff->edited = 1;
    buff->changed = 1;
    return 1;
}
int buffer_load(Buffer *buff, const char *file_name){
    buffer_free(buff);
    buff->file_name = file_name;
    FILE *pFile = fopen(file_name, "r");
    if(pFile != NULL){
        char tmp[MAX_LINE+1];
        while(fgets(tmp, sizeof(tmp), pFile) != NULL){
            int len = strlen(tmp);
            if(len > 0 && tmp[len-1] == '\n') tmp[len-1] = '\0';
            int p = buffer_insert_line(buff, buff->line_num, tmp);
            if(p == 0){
                fclose(pFile);
                buffer_free(buff);
                return 0;
            }
        }
        if(ferror(pFile) != 0){
            fclose(pFile);
            buffer_free(buff);
            return 0;
        }
        fclose(pFile);
    }
    if(buff->line_num == 0){
        int p = buffer_insert_line(buff, 0, "");
        if(p == 0) return 0;
        buff->empty = 1;
    }
    buff->edited = 0;
    buff->changed = 0;
    return 1;
}
int buffer_save(Buffer *buff){
    FILE *pFile = fopen(buff->file_name, "wb");
    if(pFile == NULL) return 0;
    if(buff->empty == 0){
        for(int i = 0; i < buff->line_num; i++){
            fputs(buff->buffer_line[i], pFile);
            fputc('\n', pFile);
        }
    }
    if(ferror(pFile) != 0){
        fclose(pFile);
        return 0;
    }
    if(fclose(pFile) != 0) return 0;
    buff->edited = 0;
    return 1;
}
int buffer_split_line(Buffer *buff, int line, int col){
    int p = buffer_insert_line(buff, line+1, &buff->buffer_line[line][col]);
    if(p == 0) return 0;
    buff->buffer_line[line][col] = '\0';
    return 1;
}
int buffer_join_lines(Buffer *buff, int line){
    int len_a = strlen(buff->buffer_line[line]);
    int len_b = strlen(buff->buffer_line[line+1]);
    if(len_a + len_b > MAX_LINE-1) return 0;
    char *tmp = realloc(buff->buffer_line[line], len_a + len_b + 1);
    if(tmp == NULL) return 0;
    strcpy(&tmp[len_a], buff->buffer_line[line+1]);
    buff->buffer_line[line] = tmp;
    return buffer_delete_line(buff, line+1);
}
char *buffer_get_line(const Buffer *buff, int line){
    return buff->buffer_line[line];
}
int buffer_line_length(const Buffer *buff, int line){
    char *text = buffer_get_line(buff, line);
    return strlen(text);
}