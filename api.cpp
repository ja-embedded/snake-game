//Windows API HANDLE

#include <windows.h>
#include <iostream>
#include <string>
#include<math.h>

const long double PI = 3.14159265359;

struct Coord
{
	int x;
	int y;
	Coord(int new_x, int new_y)
    {
		x = new_x;
		y = new_y;
	}
};

void show_loading_symbol(Coord window_size, HANDLE handle);
double degrees_to_radians(double degrees);
HANDLE get_std_handle();
Coord get_window_size(HANDLE handle);
void show_cursor(bool choice, HANDLE handle);
void print_at(short x, short y, std::string message, HANDLE handle);

int main()
{
	HANDLE handle = get_std_handle();
	Coord window_size = get_window_size(handle);
	show_cursor(true, handle);
	show_loading_symbol(window_size, handle);
	return 0;
}

void show_loading_symbol(Coord window_size, HANDLE handle)
{       
	int radius = 12;
	int center_x = window_size.x / 2;
	int center_y = window_size.y / 2;
	double theta1 = 0;  // in radians; for printing the circle
	double theta2 = PI;  // in radians; for erasing the circle
	for (int i = 0; ; i++)
    {
		// A circle's coordinates can be found with these formulas:
		// x = radius * cos(theta)
		// y = radius * sin(theta)
		int x1 = int(radius * cos(theta1)) + center_x;
		int y1 = int(radius * sin(theta1)) + center_y;
		int x2 = int(radius * cos(theta2)) + center_x;
		int y2 = int(radius * sin(theta2)) + center_y;
		print_at(x1, y1, "*", handle);  // Print the circle.
		//print_at(x2, y2, " ", handle);  // Erase the circle.
		theta1 += degrees_to_radians(1);
		theta2 += degrees_to_radians(1);
		if (i % 5 == 0)
			Sleep(1);
	}
}

double degrees_to_radians(double degrees)
{
	return degrees * 2 * PI / 360;
}

HANDLE get_std_handle() 
{
	HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
	if (handle == INVALID_HANDLE_VALUE)
		throw "Error: Invalid handle value.";
	return handle;
}

Coord get_window_size(HANDLE handle)   
                                       
{
	CONSOLE_SCREEN_BUFFER_INFO buffer_info;
	GetConsoleScreenBufferInfo(handle, &buffer_info);
	int columns = buffer_info.srWindow.Right - buffer_info.srWindow.Left + 1;
	int rows = buffer_info.srWindow.Bottom - buffer_info.srWindow.Top + 1;
	return Coord(columns, rows);
}

void show_cursor(bool choice, HANDLE handle)
{
	CONSOLE_CURSOR_INFO cursor_info;  //initates struct instance
	GetConsoleCursorInfo(handle, &cursor_info); //gets information from void pointer address and address of struct
	cursor_info.bVisible = choice;  //is cursor visible
	SetConsoleCursorInfo(handle, &cursor_info); //not sure
}

void print_at(short x, short y, std::string message, HANDLE handle)
{
	SetConsoleCursorPosition(handle, { x, y });
	std::cout << message;
}
