#include "vim_io.h"
#include "buffer.h"
#include "editor.h"
int main(int argc,char *argv[]){
    if (argc<2) {
        printf("not found");
        return 1;
    }
    char *file_name=argv[1];
    Buffer buff;
    buffer_init(&buff);
    buffer_load(&buff,file_name);
    edit(&buff,file_name);
    buffer_free(&buff);
    return 0;
}
 