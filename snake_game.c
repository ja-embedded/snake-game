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

 void cursor_display(bool is_shown);

void board_edge();
void print_board();
SYSTEM_STATE helper_func();

SYSTEM_STATE current_state = START;
key_result key_pressed(int *ch, int *temp);
void coordinates1(int *x, int *y);

 bool x_collision(int *boundaryx);

bool y_collision(int *boundaryY);
       
void movement(int *x, int *y, const int *dx, const int *dy);

int main(void)
{

    int by = 5;
    int bx = 0;
int ch = 0;
int temp = 1000;
int x = 13;
int y = 10;

void (*collision)();

key_result arrow_directon;
   int valid_state[4][6] = {
    
   //{R, L, U, D}
     {1, 0, 1, 1},  //R
     {0, 1, 1, 1},  //L
     {1, 1, 1, 0},  //U
     {1, 1, 0, 1},  //D
     };

   cursor_display(false);
   coordinates1(&bx, &by);
   print_board();


   
    while(1){

        arrow_directon = key_pressed(&ch, &temp);
            switch(current_state){
                case START:
                    if((KEY_NOT_PRESSED == arrow_directon) ||( 71 == arrow_directon)){
                        coordinates1(&x, &y);
                        printf("O");
                        current_state = START;
                        break; 
                    }
                    else{
                        current_state = helper_func(arrow_directon);
                        coordinates1(&x, &y);


                        
                        break;
                    }

                case RIGHT:
                    
                 
                    if((UPKEY_PRESSED == arrow_directon) && (valid_state[0][2] == 1)){
                        current_state = UP;
                        break;}

                    if((DOWNKEY_PRESSED == arrow_directon) && (valid_state[0][3] == 1)){
                        current_state = DOWN;
                        break;}

                    if( TRUE ==  x_collision(&x)){
                        x--;
                        coordinates1(&x, &y);
                        printf("O");
                        current_state = STOP;
                        break;
                        }

                    else if(TRUE == y_collision(&y)){
                
                        y = (16 == y) ? 15 : 6;
                        current_state = RIGHT;
                        break;
                    }    

                    else{
                        movement(&x, &y, &POS_MOV, &NO_MOV);

                        current_state = RIGHT;
                        break;
                    }

                case LEFT:
  

                    if((UPKEY_PRESSED == arrow_directon) && (valid_state[1][2] == 1)){
                        current_state = UP;
                        break;}

                    if((DOWNKEY_PRESSED == arrow_directon) && (valid_state[1][3] == 1)){
                        current_state = DOWN;
                        break;}

                    if( TRUE ==  x_collision(&x)){
                        x++;
                        coordinates1(&x, &y);
                        printf("O");
                        current_state = STOP;
                        break;
                        }

                    else if(TRUE == y_collision(&y)){
                
                        y = (16 == y) ? 15 : 6;
                        current_state = LEFT;
                        break;
                    }
                    else{
                        movement(&x, &y, &NEG_MOV, &NO_MOV);
                        current_state = LEFT;
                        break;
                    }    

                case UP:

                    if((RIGHTKEY_PRESSED == arrow_directon) && (valid_state[2][0] == 1)){
                        current_state = RIGHT;
                        break;}

                    if((LEFTKEY_PRESSED == arrow_directon) && (valid_state[2][1] == 1)){
                        current_state = LEFT;
                        break;}

                     if( TRUE ==  y_collision(&y)){
                        y++;
                       coordinates1(&x, &y);
                       printf("O");
                       current_state = STOP;
                        break;
                        }
                    else if(TRUE == x_collision(&x)){
                
                        x = (28 == x) ? 27 : 1;
                        current_state = UP;
                        break;
                    }

                    else{
                        movement(&x, &y, &NO_MOV, &NEG_MOV);
                        current_state = UP;
                        break;
                    }        

                case DOWN:
                    if((RIGHTKEY_PRESSED == arrow_directon) && (valid_state[3][0] == 1)){
                        current_state = RIGHT;
                        break;}

                    if((LEFTKEY_PRESSED == arrow_directon) && (valid_state[3][1] == 1)){
                        current_state = LEFT;
                        break;}
                        
                    if( TRUE ==  y_collision(&y)){
                       y--;
                       coordinates1(&x, &y);
                       printf("O");
                       current_state = STOP;
                        break;
                        }
                    else if(TRUE == x_collision(&x)){
                
                        x = (28 == x) ? 27 : 1;
                        current_state = DOWN;
                        break;
                    }
                    else{
                        movement(&x, &y, &NO_MOV, &POS_MOV);
                        current_state = DOWN;
                        break;
                    }        


                 case STOP:
                    if(71 == arrow_directon){
                        coordinates1(&x, &y);
                        printf(" ");
                        x = 13; y = 10;
                        current_state = START;
                         break;}

                    else {
                        current_state = STOP;
                        break;
    
         }
    
}
    }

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




void coordinates1(int *x, int *y){
     COORD coord;

     coord.X = *x;
     coord.Y = *y;

    *x = coord.X;
    *y = coord.Y;
    SetConsoleCursorPosition(h_out(), coord);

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




    bool collisionTrue(int *boundaryx, int *boundaryY){
        if((28 == *boundaryx) || (0 == *boundaryx) || (5 == *boundaryY) || (16 == *boundaryY)) return true;

        else return false;
        
    }   

    bool x_collision(int *boundaryx){
        if((28 == *boundaryx) || (0 == *boundaryx)) return true;

        else return false;
    }

    bool y_collision(int *boundaryY){
         if((5 == *boundaryY) || (16 == *boundaryY)) return true;

        else return false;
    }
       

    ///I think ill have to change the logic, 
    void movement(int *x, int *y, const int *dx, const int *dy){
        int X = *x;    int Y = *y;   const int tempx = *dx;     const int tempy = *dy;  
        // X += tempx;
        // Y += tempy;
        coordinates1(&X, &Y);
        printf("O");
        Sleep(400);
       
        coordinates1(&X, &Y);
        printf(" ");
        //printf("%c", (X != 27) ? ' ': 'O');

        X += tempx;
        Y += tempy;
          *x = X;
        *y = Y;
    }
