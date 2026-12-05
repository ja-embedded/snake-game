#include <conio.h>
#include <stdio.h>

typedef enum {
    RIGHTKEY_PRESSED = 77,
    LEFTKEY_PRESSED  = 75,
    UPKEY_PRESSED    = 72,
    DOWNKEY_PRESSED  = 80,
    KEY_NOT_PRESSED   = 1000,
} key_code;

typedef int key_result;



key_result key_pressed(int *ch, int *temp){
    
    // int ch = 0;
    // int temp  =0;
 //   while (1) {
        if (_kbhit()) {
            *ch = getch(); // Read the key immediately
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
        
  //  }
}


int main() {
    int ch = 0;
    int temp = 1000;
    key_result arrow_directon;
    printf("Press the damn key boy \n");
    
    while(1){
        arrow_directon = key_pressed(&ch, &temp);

        if( UPKEY_PRESSED == arrow_directon){
            printf("Up key\n");
            Sleep(100);
        }
        else if( LEFTKEY_PRESSED == arrow_directon){
            printf("left key\n");
            Sleep(100);
        }
        else if( RIGHTKEY_PRESSED == arrow_directon){
            printf("right key\n");
            Sleep(100);
        }
        else if( DOWNKEY_PRESSED == arrow_directon){
            printf("down key\n");
            Sleep(100);
        }
        else if( KEY_NOT_PRESSED == arrow_directon){
            printf("key not key\n");
            Sleep(100);
        }


    }
}