#include <stdio.h>
#include <windows.h>

// void gotoxy( int column, int line )
//   {
//   COORD coord;
//   coord.X = column;
//   coord.Y = line;
//   SetConsoleCursorPosition(
//     GetStdHandle( STD_OUTPUT_HANDLE ),
//     coord
//     );
//   }

// // int wherex()
// //   {
// //   CONSOLE_SCREEN_BUFFER_INFO csbi;
// //   COORD                      result;
// //   if (!GetConsoleScreenBufferInfo(
// //          GetStdHandle( STD_OUTPUT_HANDLE ),
// //          &csbi
// //          ))
// //     return -1;
// //   return result.X;
// //   }

// // int wherey()
// //   {
// //   CONSOLE_SCREEN_BUFFER_INFO csbi;
// //   COORD                      result;
// //   if (!GetConsoleScreenBufferInfo(
// //          GetStdHandle( STD_OUTPUT_HANDLE ),
// //          &csbi
// //          ))
// //     return -1;
// //   return result.Y;
// //   }

//Sets the active standard interface (Ouput for console)
HANDLE h_out(){
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    if(handle == INVALID_HANDLE_VALUE)
        return INVALID_HANDLE_VALUE;
    else
        return handle;

  }


int gotox(){


}


int gotoy(){


}


int windows_size(){
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(h_out(), &csbi);





}








int main(void)
{


  printf("Standard output code is: %p", h_out());
  return 0;
}