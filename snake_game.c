#include <stdio.h>
#include <stdbool.h>
#include <windows.h>
#include <conio.h>


typedef int key_result;
typedef int CURRENT_STATE;
const int POS_MOV  = 1;
const int NO_MOV   = 0;
const int NEG_MOV  = -1;


typedef enum {
    START,   //0
    UP,      //1 and so on
    LEFT,
    RIGHT,
    DOWN,
    STOP,
} SYSTEM_STATE;


typedef enum {
    RIGHTKEY_PRESSED = 77,
    LEFTKEY_PRESSED  = 75,
    UPKEY_PRESSED    = 72,
    DOWNKEY_PRESSED  = 80,
    KEY_NOT_PRESSED   = 1000,
} key_code;


//Sets the active standard interface (Ouput for console)
HANDLE h_out();

 void gotoxy( int x, int y);

 void cursor_display(bool is_shown);

void board_edge();
void print_board();
SYSTEM_STATE helper_func();

SYSTEM_STATE current_state = START;
key_result key_pressed(int *ch, int *temp);
void coordinates(int *x, int *y, const int *dx, const int *dy);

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

int ch = 0;
int temp = 1000;
int x = 13;
int y = 10;

key_result arrow_directon;
   int valid_state[4][6] = {
    
   //{R, L, U, D}
     {1, 0, 1, 1},  //R
     {0, 1, 1, 1},  //L
     {1, 1, 1, 0},  //U
     {1, 1, 0, 1},  //D
     };

   cursor_display(false);
   gotoxy(0, 5);
   print_board();

   coordinates(&x, &y, &NO_MOV, &NO_MOV);
   printf("O");
    while(1){
        arrow_directon = key_pressed(&ch, &temp);
            switch(current_state){
                case START:
                    if(KEY_NOT_PRESSED == arrow_directon){
                        // coordinates(&x, &y, &NO_MOV, &NO_MOV);
                        // printf("O");
                        current_state = START;
                        break; 
                    }
                    else{
                        current_state = helper_func(arrow_directon);
                        coordinates(&x, &y, &NO_MOV, &NO_MOV);
                        Sleep(500);
                        printf(" ");
                        break;
                    }

                case RIGHT:
                    if((UPKEY_PRESSED == arrow_directon) && (valid_state[0][2] == 1)){
                        current_state = UP;
                        break;}

                    if((DOWNKEY_PRESSED == arrow_directon) && (valid_state[0][3] == 1)){
                        current_state = DOWN;
                        break;}

                    
                    coordinates(&x, &y, &POS_MOV, &NO_MOV);
                     int xR = x-1;
                     printf("O");
                     Sleep(500);
                     coordinates(&xR, &y, &POS_MOV, &NO_MOV);
                     printf(" ");
                     current_state = RIGHT;
                    break;

                case LEFT:
                    if((UPKEY_PRESSED == arrow_directon) && (valid_state[1][2] == 1)){
                        current_state = UP;
                        break;}

                    if((DOWNKEY_PRESSED == arrow_directon) && (valid_state[1][3] == 1)){
                        current_state = DOWN;
                        break;}

                    coordinates(&x, &y, &NEG_MOV, &NO_MOV);
                    int xL = x+1;
                     printf("O");
                     Sleep(500);
                     coordinates(&xL, &y, &NEG_MOV, &NO_MOV);
                     printf(" ");
                    current_state = LEFT;
                    break;

                case UP:

                    if((RIGHTKEY_PRESSED == arrow_directon) && (valid_state[2][0] == 1)){
                        current_state = RIGHT;
                        break;}

                    if((LEFTKEY_PRESSED == arrow_directon) && (valid_state[2][1] == 1)){
                        current_state = LEFT;
                        break;}

                    coordinates(&x, &y, &NO_MOV, &NEG_MOV);
                    int yU = y+1;
                     printf("O");
                     Sleep(500);
                     coordinates(&x, &yU,  &NO_MOV, &NEG_MOV);
                     printf(" ");
                    current_state = UP;
                    break;

                case DOWN:
                    if((RIGHTKEY_PRESSED == arrow_directon) && (valid_state[3][0] == 1)){
                        current_state = RIGHT;
                        break;}

                    if((LEFTKEY_PRESSED == arrow_directon) && (valid_state[3][1] == 1)){
                        current_state = LEFT;
                        break;}

                    coordinates(&x, &y, &NO_MOV, &POS_MOV);

                    int yD = y-1;
                     printf("O");
                     Sleep(500);
                     coordinates(&x, &yD,  &NO_MOV, &POS_MOV);
                     printf(" ");

                    current_state = DOWN;
                    break;

    
         }
    
}



/*
//    Sleep(1000);
//    gotoxy(50, 9);
//    printf("O");
//    Sleep(500);

//    gotoxy(50, 9);
//    printf(" ");
 

//    gotoxy(51, 9);
//    printf("O");
//    Sleep(500);

//    gotoxy(51, 9);
//    printf(" ");
//    Sleep(500);





//   cursor_display(false);
//     for (int i = 0; ; i++)
//     {
//     if(224 == getch() || 0 == getch()){
//         temp = getch();
//         if(77 == temp){
//             gotoxy(&current_location,9);
//             printf(" ");
//             gotoxy(&current_location,  9);
//             printf("O");
//             if (i % 2 == 0)
//                 Sleep(500);
//     }
         
// 	}

// }
//   //cursor_display(false);
//  // gotoxy(50,9);
//   //printf("O");
//  // while(getchar() != '\n');
*/
  return 0;
}




HANDLE h_out(){
     HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
     if(handle == INVALID_HANDLE_VALUE)
         return INVALID_HANDLE_VALUE;
     else
         return handle;
   }



   key_result key_pressed(int *ch, int *temp){
    
    if (_kbhit()) {
        *ch = getch(); 
        if(224 == (*ch )|| 0 == (*ch))
            *temp = getch();
        }
     
    switch(*temp){
        case 72:
            return UPKEY_PRESSED;
        case 75:
            return LEFTKEY_PRESSED;
        case 77:
            return RIGHTKEY_PRESSED;
        case 80:
            return DOWNKEY_PRESSED;
        case 1000: 
            return KEY_NOT_PRESSED  ;                        
        }
}

void gotoxy(int x, int y){
    COORD coord;
    //HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(h_out(), coord); }


void coordinates(int *x, int *y, const int *dx, const int *dy){
     COORD coord;

     coord.X = *x;
     coord.Y = *y;
     int tempx = *dx;
     int tempy = *dy;
     
    coord.X += tempx;
    coord.Y += tempy;

    *x = coord.X;
    *y = coord.Y;
    SetConsoleCursorPosition(h_out(), coord);
    // Sleep(1000);

}


void cursor_display(bool is_shown){
     CONSOLE_CURSOR_INFO cursor;
     cursor.dwSize   =  10;
     cursor.bVisible = is_shown;
     SetConsoleCursorInfo(h_out(), &cursor);
 }


void board_edge(){
    for(int i = 0; i<29; i++){
         printf("#");
     } 
     printf("\n");
 }

void print_board(){
    board_edge();
    for(int i =0; i<10; i++){
        printf("#");

        for(int i = 0; i<27; i++){
            printf(" ");
        }
        printf("#\n");
     }    
     board_edge();
 }


 SYSTEM_STATE helper_func(key_result arrow_direction){
     if(UPKEY_PRESSED    == arrow_direction)  return  UP;
     if(LEFTKEY_PRESSED  == arrow_direction)  return  LEFT;
     if(RIGHTKEY_PRESSED == arrow_direction)  return  RIGHT;
     if(DOWNKEY_PRESSED  == arrow_direction)  return  DOWN;

}

