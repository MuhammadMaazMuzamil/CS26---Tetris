// Roll Number: BSCS-26052
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include "raylib.h"
using namespace std;

Picture img; // Draw everything into this Picture and display() will show it in a window.
int board[20][10] = {0};
const int SHAPES[7][4][4] = {
    {{0, 0, 0, 0},
     {1, 1, 1, 1},
     {0, 0, 0, 0},
     {0, 0, 0, 0}},
    {{1, 1, 1, 0},
     {1, 0, 0, 0},
     {0, 0, 0, 0},
     {0, 0, 0, 0}},
    {{1, 1, 1, 0},
     {0, 1, 0, 0},
     {0, 0, 0, 0},
     {0, 0, 0, 0}},
    {{1, 1, 1, 0},
     {0, 0, 1, 0},
     {0, 0, 0, 0},
     {0, 0, 0, 0}},
    {{0, 1, 1, 0},
     {0, 1, 1, 0},
     {0, 0, 0, 0},
     {0, 0, 0, 0}},
    {{0, 1, 1, 0},
     {1, 1, 0, 0},
     {0, 0, 0, 0},
     {0, 0, 0, 0}},
    {{1, 1, 0, 0},
     {0, 1, 1, 0},
     {0, 0, 0, 0},
     {0, 0, 0, 0}}
};
struct Piece{
    int type;
    int row;
    int col;
    int grid[4][4];
};

void spawn_piece(Piece&p){
    p.type = rand() % 7;
    int row = 0;
    while(row < 4){
        int col = 0;
        while(col < 4){
            p.grid[row][col] = SHAPES[p.type][row][col];
            col++;
        }
        row++;
    }
    p.row = 0;
    p.col = 3;
}

int main() {
    img.W = 300;
    img.H = 600;

    cout << "Q: quit\n";
    Piece current_piece;
    spawn_piece(current_piece);
    double last_drop_time = get_time();
    double drop_interval = 0.5;

    while (display(img, 60)) {
        if (get_time() - last_drop_time >= drop_interval) {
            current_piece.row++;
            last_drop_time = get_time();
        }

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

        int i = 0;
        while (i < 4) {
            int j = 0;
            while (j < 4) {
                if (current_piece.grid[i][j] != 0) {
                    draw_cell(img, current_piece.row + i, current_piece.col + j, current_piece.type + 1);
                }
                j++;
            }
            i++;
        }
        if (is_key_pressed('A') || is_key_pressed(KEY_LEFT)) {
            current_piece.col--;
        }
        if (is_key_pressed('D') || is_key_pressed(KEY_RIGHT)) {
            current_piece.col++;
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
