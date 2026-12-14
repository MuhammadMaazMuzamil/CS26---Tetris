// Roll Number: BSCS-26052
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img; // Draw everything into this Picture and display() will show it in a window.
int board[20][10] = {0};

int main() {
    img.W = 300;
    img.H = 600;

    cout << "Q: quit\n";
    board[19][0] = 1; board[19][1] = 2; board[18][0] = 4;
    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }
        // Your game goes here.
        clear_screen(img, 0, 0, 0);
        int row = 0;
        while (row < 20) {
            int col = 0;
            while (col < 10) {
                draw_cell(img, row, col, board[row][col]);
                col++;
            }
            row++;
        }

    }

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ tetris.cpp helper.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./tetris_app.exe

Build and run on macOS:
g++ -std=c++17 tetris.cpp helper.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./tetris_app

Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
