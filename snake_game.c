#include <stdio.h>
#include <stdbool.h>
#include <windows.h>
#include <conio.h>

//Sets the active standard interface (Ouput for console)
HANDLE h_out(){
     HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
     if(handle == INVALID_HANDLE_VALUE)
         return INVALID_HANDLE_VALUE;
     else
         return handle;
   }

 void gotoxy( int x, int y){
    COORD coord;
    //HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(h_out(), coord);
    

}

 void cursor_display(bool is_shown){
     CONSOLE_CURSOR_INFO cursor;
     cursor.dwSize   =  10;
     cursor.bVisible = is_shown;
     SetConsoleCursorInfo(h_out(), &cursor);
 }


//CONSOLE_CURSOR_INFO

// COORD windows_size(HANDLE Handle){
//     CONSOLE_SCREEN_BUFFER_INFO csbi;
//     GetConsoleScreenBufferInfo(h_out(), &csbi);
//      int columns = csbi.srWindow.Right - csbi.srWindow.Left   + 1 ;// Size 10 -- 9-0 + 1 = 10
//      int rows    = csbi.srWindow.Top   - csbi.srWindow.Bottom + 1 ;// Size 10 -- 9-0 + 1 = 10
//     return COORD(columns, rows);

// }

int main(void)
{
   int current_location = 50;
   int updated_location;
  cursor_display(false);
    for (int i = 0; ; i++)
    {
    if(224 == getch() || 0 == getch()){
        if(77 == getch()){
            gotoxy(current_location-1,9);
            printf(" ");
            gotoxy(current_location+1,  9);
            printf("O");
            if (i % 2 == 0)
                Sleep(500);
    }
         else if(75 == getch()){
            gotoxy(current_location-i+1,9);
            printf(" ");
            gotoxy(current_location-i,  9);
            printf("O");
            if (i % 2 == 0)
                Sleep(500);
         }
	}

}
  //cursor_display(false);
 // gotoxy(50,9);
  //printf("O");
 // while(getchar() != '\n');

  return 0;
}







/*/******************************************************************************

                            Online C Compiler.
                Code, Compile, Run and Debug C program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

// void board_edge(){
//     for(int i = 0; i<17; i++){
//         printf("#");
//     }
    
//     printf("\n");
// }

// void print_board(){
//      board_edge();
//     for(int i =0; i<13; i++){
//         printf("#");
//         for(int i = 0; i<15; i++){
//             printf(" ");
//         }
//         printf("#\n");
//     }    
//     board_edge();
// }

// int main()
// {
//     int value;
  
    
//     while(getch() != '#' ){
//     }    
    

//     return 0;
// } */