#include <conio.h>
#include <stdio.h>

const int POS_MOV  = 1;
const int NO_MOV   = 0;
const int NEG_MOV  = -1;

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

typedef int key_result;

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


int main() {
    int ch = 0;
    int temp = 1000;
    int x  = 50;
    int y =  10;

    COORD loc;
    key_result arrow_directon;
    printf("Press the damn key boy \n");
    
    while(1){
        arrow_directon = key_pressed(&ch, &temp);
        switch(arrow_directon){
        case UPKEY_PRESSED:
            coordinates(&x, &y, &NO_MOV ,&POS_MOV);
            break;
        case LEFTKEY_PRESSED:
            coordinates(&x, &y, &NEG_MOV, &NO_MOV);
            break;
        case RIGHTKEY_PRESSED:
            coordinates(&x, &y, &POS_MOV, &NO_MOV);
            break;
        case DOWNKEY_PRESSED:
            coordinates(&x, &y, &NO_MOV ,&NEG_MOV);
            break;
        case KEY_NOT_PRESSED: 
            coordinates(&x, &y, &NO_MOV ,&NO_MOV);
            break;                      
        }
}

}


