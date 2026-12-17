#include "vim_io.h"
#include "editor.h"
#define max_lines 100
#define max_char 256
char lines[max_lines][max_char];
int line_count=0;
void mode(FILE *file)
{
    while (line_count < 100 && fgets(lines[line_count], 256, file) != NULL)
        {lines[line_count][strcspn(lines[line_count], "\n")] = '\0';
        line_count++;}
    if (line_count == 0)    line_count = 1;  

    int insert = 0;        /* 0 = Normal, 1 = Insert */
    int key = 0;
    int row = 0;
    int col = 0;
    int waiting_d=0;
    while (1) {
        clear_screen(); 
        for (int i = 0; i < line_count; i++)
            printf("%s\n", lines[i]);   
        printf("\n\nMode: %s\n", insert ? "INSERT" : "NORMAL");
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
        else if (key >= 32 && key <= 126) {
            lines[row][col]=key;}
        switch(key){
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
                default:
                    break;    
            }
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

int main(int argc,char *argv[]){
    if(argc<2) {
        printf("invalid");
        return 1;
    }
    else {
        FILE *file=fopen(argv[1],"r");
        printf("open file sucess");
        fprintf(file,"test");
        mode(file);
        fclose(file);
    }

    return 0;
}