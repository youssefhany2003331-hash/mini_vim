#include "vim_io.h"
#include "buffer.h"
#include "editor.h"
void edit(Buffer* buff,const char *file_name)
{ 
    EditorMode mode = NORMAL_MODE;        
    int key = 0;
    int line = 0;
    int col = 0;
    int waiting_d=0;
    int len_line ;
    int line_num ;
    while (1) {
        len_line = (int)strlen(buff->buffer_line[line]);
        line_num = buff->line_num;
        clear_screen(); 
        for (int i = 0; i < line_num ; i++)
            printf("%s\n", buff->buffer_line[i]);   

        if (mode==NORMAL_MODE)  printf("\n\n--NORMAL--\n");
        else if (mode==INSERT_MODE)  printf("\n\n--INSERT--\n");
        else if (mode==COMMAND_MODE)  printf("\n\n--COMMAND--\n");

        //print mode
        printf("Last key code: %d\n", key);
        printf("Last key char: %c\n", key);
        printf("Cursor in (%d,%d) ",line,col);

        move_cursor(line+1, col+1);        // cursor
        fflush(stdout);

        key = read_key();
        if (key == VIM_KEY_EOF)
            break;
        //in insert
        if (mode==INSERT_MODE) {
        switch (key)
        {             
            case VIM_KEY_ESC:
                mode=NORMAL_MODE;
                if (col > 0) col--;
                break;

            case VIM_KEY_LEFT:
                if (col > 0)
                    col--;
                break;

            case VIM_KEY_DOWN:
                if(line<len_line-1)
                    line++;
                break;

            case VIM_KEY_UP:
                if (line > 0)
                    line--;
                break;
            
            case VIM_KEY_RIGHT:
                if (col<len_line)                
                    col++;
                break;

            case VIM_KEY_ENTER:
                buffer_split_line(buff, line,  col);
                line++;
                col=0;
                break;

            case VIM_KEY_BACKSPACE:
                if (col > 0) {
                    buffer_delete_char(buff, line, col - 1);  
                    col--;
                } else if (line > 0) {
                    col = (int)strlen(buff->buffer_line[line - 1]);  
                    buffer_join_lines(buff, line-1);
                    line--;
                    }
                break;
            
            default:
                if (key >= 32 && key <= 126) {
                    buffer_insert_char(buff, line, col, key);
                    col++;
                }
                break;
            }
    }    

        //In normal
        else if (mode==NORMAL_MODE)  {
            if (key != 'd') //if not d to make dd
                waiting_d = 0;
            switch (key) {
                case ':':                // to the command prompt
                    mode=COMMAND_MODE;
                    break;

                case 'i':                // to insert before cursor
                    mode=INSERT_MODE;
                    break;

                case 'a':                // to insert after cursor
                    mode=INSERT_MODE;
                    col++;
                    break;

                case 'd':                //dd Delete the current line.
                    if (waiting_d) {
                        buffer_delete_line(buff,line);
                        waiting_d = 0;
                    } else {
                        waiting_d = 1;      // first d
                    }
                    break;  
                                    
                case 'h':                 // left
                case VIM_KEY_LEFT:
                    if (col > 0)
                        col--;
                    break;

                case 'j':                 // down
                case VIM_KEY_DOWN:
                    if(line<line_num-1)
                        line++;
                    break;

                case 'k':                 // up
                case VIM_KEY_UP:
                    if (line > 0)
                        line--;
                    break;
                
                case 'l':                //right
                case VIM_KEY_RIGHT:                
                    if (col<len_line-1)                
                        col++;
                    break;
                
                case 'x':      //elete the character under the cursor.
                    buffer_delete_char(buff, line , col);
                    break;
                
                case 'o':      //Open a new line below the current line and enter Insert mode.
                    buffer_insert_line(buff, ++line,"");
                    col=0;
                    mode=INSERT_MODE;
                    break;
                
                case 'O':      //Open a new line above the current line and enter Insert mode.
                    buffer_insert_line(buff, --line,"");
                    col=0;
                    mode=INSERT_MODE;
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
        else if(mode==COMMAND_MODE){
            switch (key)
            {             
            default:
                break;
            }   
        }
    }
}
