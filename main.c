#include "vim_io.h"
void mode(){
    int insert = 0;        /* 0 = Normal, 1 = Insert */
    int key = 0;
    while (1) {
        clear_screen();
        printf("Mode: %s\n", insert ? "INSERT" : "NORMAL");
        printf("Last key code: %d\n", key);
        printf("Last key char: %c\n", key);
        fflush(stdout);        

        key = read_key();      
        if (key == VIM_KEY_EOF)
            break;

        if (insert) {
            if (key == VIM_KEY_ESC)
                insert = 0;
        } else {
            if (key == 'i')
                insert = 1;
            else if (key == 'q')   
                break;
        }
    }
}
int main(void)
{
    mode();
    return 0;
}
