#include "vim_io.h"
#include "editor.h"
void mode(void)
{
    int insert = 0;        /* 0 = Normal, 1 = Insert */
    int key = 0;
    int row = 1;
    int col = 1;
    int waiting_d=0;
    while (1) {
        clear_screen();
        printf("Mode: %s\n", insert ? "INSERT" : "NORMAL");
        printf("Last key code: %d\n", key);
        printf("Last key char: %c\n", key);
        printf("Cursor in (%d,%d) ",row,col);
        move_cursor(row, col);        // cursor
        fflush(stdout);

        key = read_key();
        if (key == VIM_KEY_EOF)
            break;

        if (insert) {
            if (key == VIM_KEY_ESC)
                insert = 0;
        } 
        //In normal
        else {
            if (key != 'd') //if not d to make dd
                waiting_d = 0;
            switch (key) {
                case ':':                // to the command prompt
                    break;

                case 'i':                // to insert before cursor
                    insert = 1;
                    break;

                case 'a':                // to insert after cursor
                    insert = 1;
                    col++;
                    break;

                case 'd':
                    if (waiting_d) {
                        // pass
                        waiting_d = 0;
                    } else {
                        waiting_d = 1;      // first d
                    }
                    break;  
                                    
                case 'h':                 // left
                case VIM_KEY_LEFT:
                    if (col > 1)
                        col--;
                    break;

                case 'j':                 // down
                case VIM_KEY_DOWN:
                    row++;
                    break;

                case 'k':                 // up
                case VIM_KEY_UP:
                    if (row > 1)
                        row--;
                    break;
                
                case 'l': //right
                case VIM_KEY_RIGHT:                
                    col++;
                    break;
                
                case 'x':      //elete the character under the cursor.
                    break;
                
                case 'o':      //Open a new line below the current line and enter Insert mode.
                    break;
                
                case 'O':      //Open a new line above the current line and enter Insert mode.
                    break;
                
                case 'u':      //Undo the last change.
                    break;
                
                case VIM_KEY_CTRL_R:    //Redo the last undone change.
                    break;
                   
                default:
                    break;
            }
            if (key == 'q')  //break
                break;
        }
    }
}
void main(){
    mode();
}