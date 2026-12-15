#include "vim_io.h"
int main(int argc,char *argv[]){
    if(argc<2) {
        printf("invalid");
        return 1;
    }
    else {
        FILE *file=fopen(argv[1],"w");
        printf("open file sucess");
        fprintf(file,"test");
        fclose(file);
    }
    return 0;
}