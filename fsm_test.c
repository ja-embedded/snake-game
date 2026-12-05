#include <stdio.h>

 typedef struct {
    int x;
    int y;
  } COORD;


typedef struct {
    // START,
    // RIGHT,
    // LEFT,
    // UP,
    // DOWN,
    // STOP,
    int arr[6][6];
} SYSTEM_STATE;

typedef enum {
    RIGHTKEY_PRESSED = 77,
    LEFTKEY_PRESSED  = 75,
    UPKEY_PRESSED    = 72,
    DOWNKEY_PRESSED  = 80,
    KEY_NOT_PRESSED   = 1000,
} key_code;

typedef int key_result;
key_result key_pressed(int *ch, int *temp);

void coordinates(int x, int y){
    COORD coord;
    coord.x = int x;
    coord.y = int y;
    
}



int main()
{
//     SYSTEM_STATE valid_state = {
//     {
//    // {0, 1, 1, 1, 1, 0},
   
//     {0, 1, 0, 1, 1, 1},
//     {0, 0, 1, 1, 1, 1},
//     {0, 1, 1, 1, 0, 1},
//     {0, 1, 1, 0, 1, 1},
    
//    /// {1, 0, 0, 0, 0, 0}
    
//     }
//     };
    
   
//     while(1){
    
//         swtich(current_state)
//             case 0 (START)
             
//                 if(keyobard returns = key_notpress)
//                     dont move at all
//                     matain state
//                 else if(keyboard returns RIGHTKEY_PRESSED)
//                     update current state with right state
//                     break;
                      
//                 else if(keyboard reutnrs left number)
//                             update current state with left state
//                             break;
//                 else if(keyboard reutnrs up number)
//                             update current state with up state
//                             break;
        
//                 else if(keyboard reutnrs down number)
//                             update current state with down state
//                             break;
                        
//             case 1 (Right state)
//                if( Check(Collision) =1 )
//                     coordinates do not change aka stop moving
//                     current state = STOP
//                     break,
//                 if(key_board returns UPKEY_PRESSED and T[2][4] = 1)
//                         update current state with up state
//                         break;
//                 if(keyboard reutnrs DOWNKEY_PRESSED and T[2][5] = 1)
//                         update current state with down state
//                         break;
//                 x+1;
//                 current state maintans   
            
//             case 2 (Left state)
//                if( Check(Collision) =1 )
//                     coordinates do not change aka stop moving
//                     current state = STOP
//                     break,
//                 if(key_board returns UPKEY_PRESSED and T[3][4] = 1)
//                         update current state with up state
//                         break;
//                 if(keyboard reutnrs DOWNKEY_PRESSED and T[2][5] = 1)
//                         update current state with down state
//                         break;
//                  x-1;
//                 current state maintans   
                    
//             case 3 (UP state)
//                if( Check(Collision) =1 )
//                     coordinates do not change aka stop moving
//                     current state = STOP
//                     break,
//                 if(key_board returns RIGHTKEY_PRESSED and T[4][2] = 1)
//                         update current state with right state
//                         break;
//                 if(keyboard reutnrs LEFTKEY_PRESSED_PRESSED and T[4][3] = 1)
//                         update current state with left state
//                         break;
//                 y+1;
//                 current state maintans   
                
//              case 4 (Down state)
//                if( Check(Collision) =1 )
//                     coordinates do not change aka stop moving
//                     current state = STOP
//                     break,
//                 if(key_board returns RIGHTKEY_PRESSED and T[5][2] = 1)
//                         update current state with right state
//                         break;
//                 if(keyboard reutnrs LEFTKEY_PRESSED_PRESSED and T[5][3] = 1)
//                         update current state with left state
//                         break;
//                 y-1;
//                 current state maintans       
                
//                 case 5 STOP
//                     if enter pressed
//                         current state becomes START state
//                     else
//                         position doesnt change
//                         maintain current state

        
//     }
    
    

//     return 0;
}




key_result key_pressed(int *ch, int *temp){
    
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


