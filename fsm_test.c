#include <stdio.h>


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
    //int arr[6][6];
} SYSTEM_STATE;


typedef enum {
    RIGHTKEY_PRESSED = 77,
    LEFTKEY_PRESSED  = 75,
    UPKEY_PRESSED    = 72,
    DOWNKEY_PRESSED  = 80,
    KEY_NOT_PRESSED   = 1000,
} key_code;


 typedef struct {  //simulating coordinates of
    int x;
    int y;
    int dx;
    int dy;
  } COORD;

SYSTEM_STATE current_state = START;
key_result key_pressed(int *ch, int *temp);
void coordinates(int *x, int *y, const int *dx, const int *dy);

int main()
{

    int ch = 0;
    int temp = 1000;
    int x  = 50;
    int y =  10;

    COORD loc;
    key_result arrow_directon;
   int valid_state[4][6] = {
    // {0, 1, 1, 1, 1, 0},
   
     {0, 1, 0, 1, 1, 1},
     {0, 0, 1, 1, 1, 1},
     {0, 1, 1, 1, 0, 1},
     {0, 1, 1, 0, 1, 1},
    
//    /// {1, 0, 0, 0, 0, 0}
    
//     }
     };
    
   
     while(1){

        arrow_directon = key_pressed(&ch, &temp);
        
            switch(current_state){
                case START:
                    if(KEY_NOT_PRESSED == arrow_directon){
                        coordinates(&x, &y, &NO_MOV ,&NO_MOV);
                        current_state = START;
                        break; }

                    else if(UPKEY_PRESSED == arrow_directon){
                        current_state = UP;
                        break; }
                      
                    else if(LEFTKEY_PRESSED == arrow_directon){
                        current_state = LEFT;
                        break; }
                    else if(RIGHTKEY_PRESSED == arrow_directon){
                        current_state = RIGHT;
                        break; }
                    else if(DOWNKEY_PRESSED == arrow_directon){
                        current_state = DOWN;
                        break; }
                        
                case RIGHT:
//                if( Check(Collision) =1 )
//                     coordinates do not change aka stop moving
//                     current state = STOP
//                     break,
                    if((UPKEY_PRESSED == arrow_directon) && (valid_state[1][4] = 1)){
                        current_state = UP;
                        break;}

                    if((DOWNKEY_PRESSED == arrow_directon) && (valid_state[1][5] = 1)){
                        current_state = DOWN;
                        break;}

                    coordinates(&x, &y, &POS_MOV, &NO_MOV);
                    current_state = RIGHT;
                    break;

                case LEFT:
//                if( Check(Collision) =1 )
//                     coordinates do not change aka stop moving
//                     current state = STOP
//                     break,
                    if((UPKEY_PRESSED == arrow_directon) && (valid_state[2][4] = 1)){
                        current_state = UP;
                        break;}

                    if((DOWNKEY_PRESSED == arrow_directon) && (valid_state[2][5] = 1)){
                        current_state = DOWN;
                        break;}

                    coordinates(&x, &y, &NEG_MOV, &NO_MOV);
                    current_state = LEFT;
                    break;

                case UP:
//                if( Check(Collision) =1 )
//                     coordinates do not change aka stop moving
//                     current state = STOP
//                     break,
                    if((RIGHTKEY_PRESSED == arrow_directon) && (valid_state[3][2] = 1)){
                        current_state = RIGHT;
                        break;}

                    if((LEFTKEY_PRESSED == arrow_directon) && (valid_state[3][3] = 1)){
                        current_state = LEFT;
                        break;}

                    coordinates(&x, &y, &NO_MOV, &POS_MOV);
                    current_state = UP;
                    break;

                case DOWN:
//                if( Check(Collision) =1 )
//                     coordinates do not change aka stop moving
//                     current state = STOP
//                     break,
                    if((RIGHTKEY_PRESSED == arrow_directon) && (valid_state[4][2] = 1)){
                        current_state = RIGHT;
                        break;}

                    if((LEFTKEY_PRESSED == arrow_directon) && (valid_state[4][3] = 1)){
                        current_state = LEFT;
                        break;}

                    coordinates(&x, &y, &NO_MOV, &NEG_MOV);
                    current_state = DOWN;
                    break;
                
//                 case 5 STOP
//                     if enter pressed
//                         current state becomes START state
//                     else
//                         position doesnt change
//                         maintain current state

    
         }
    
}

return 0;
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


void coordinates(int *x, int *y, const int *dx, const int *dy){
     COORD coord;

     coord.x = *x;
     coord.y = *y;
     coord.dx = *dx;
     coord.dy = *dy;
     
     *x = coord.x + coord.dx;
     *y = coord.y + coord.dy;

     printf("New Direction: ( %i, %i)\n", coord.x, coord.y);
     Sleep(1000);

}


