// Roll Number: BSCS-26052
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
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

bool can_place(int row, int col, int grid[4][4]) {
    int i = 0;
    while (i < 4) {
        int j = 0;
        while (j < 4) {
            if (grid[i][j] != 0) {
                int boardRow = row + i;
                int boardCol = col + j;
                if (boardRow < 0 || boardRow >= 20 || boardCol < 0 || boardCol >= 10 || board[boardRow][boardCol] != 0) {
                    return false;
                }
            }
            j++;
        }
        i++;
    }
    return true;
}

void rotate(Piece& current_piece) {
    int rotated[4][4] = {0};
    if (current_piece.type != 4) {
        if (current_piece.type == 0) {
            int i = 0;
            while (i < 4) {
                int j = 0;
                while (j < 4) {
                    rotated[j][3 - i] = current_piece.grid[i][j];
                    j++;
                }
                i++;
            }
            if (can_place(current_piece.row, current_piece.col, rotated)) {
                i = 0;
                while (i < 4) {
                    int j = 0;
                    while (j < 4) {
                        current_piece.grid[i][j] = rotated[i][j];
                        j++;
                    }
                    i++;
                }
            }
        }  
        else {
            int i = 0;
            while (i < 3) {
                int j = 0;
                while (j < 3) {
                    rotated[j][2 - i] = current_piece.grid[i][j];
                    j++;
                }
                i++;
            }
            if (can_place(current_piece.row, current_piece.col, rotated)) {
                i = 0;
                while (i < 4) {
                    int j = 0;
                    while (j < 4) {
                        current_piece.grid[i][j] = rotated[i][j];
                        j++;
                    }
                    i++;
                }
            }
        }
    }
}

int clear_lines() {
    int lines_cleared = 0;
    int row = 19;
    while (row >= 0) {
        bool full_line = true;
        int col = 0;
        while (col < 10) {
            if (board[row][col] == 0) {
                full_line = false;
                break;
            }
            col++;
        }
        if (full_line) {
            lines_cleared++;
            int r = row;
            while (r > 0) {
                int c = 0;
                while (c < 10) {
                    board[r][c] = board[r - 1][c];
                    c++;
                }
                r--;
            }
            int c = 0;
            while (c < 10) {
                board[0][c] = 0;
                c++;
            }
            row++;
        }
        row--;
    }
    return lines_cleared;
}

bool is_clicked(int x, int y, int w, int h) {
    if (!is_mouse_left_pressed()) {
        return false;
    }
    Position pos = get_mouse_pos();
    return (pos.x >= x && pos.x < x + w && pos.y >= y && pos.y < y + h);
}

int main() {
    int score = 0;
    img.W = 480;
    img.H = 600;

    cout << "Q: quit\nA / Left Arrow: move left\nD / Right Arrow: move right\nS / Down Arrow: move down\n W / Up Arrow: rotate\n";
    Piece current_piece;
    double last_drop_time = get_time();
    double drop_interval = 0.5;
    bool seeded = false;

    int state = 0;  //0=menu, 1=playing, 2=paused, 3=gameover
    
    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }

        if (state == 0){
            clear_screen(img, 0, 0, 0);
            draw_text(img, "TETRIS", 171, 100, 6, 255, 255, 255);
            draw_rect(img, 140, 280, 200, 50, 40, 180, 90);
            draw_text(img, "START", 202, 295, 4, 255, 255, 255);

            if (is_clicked(140, 280, 200, 50) || is_key_pressed(257)) {
                state = 1;
                last_drop_time = get_time();
            }
        }
        else if (state == 1) {
            if (!seeded) {
                if (get_time() <= 0) {
                    continue;
                }
                srand((unsigned int)(get_time() * 100000));
                spawn_piece(current_piece);
                last_drop_time = get_time();
                seeded = true;
            }

            if (is_key_pressed(256)) {
                state = 2;
            }
    
            if (is_key_pressed('S') || is_key_pressed(264) || is_key_down('S') || is_key_down(264)) {
                drop_interval = 0.05;
            } 
            else {
                drop_interval = 0.5;
            }
    
            if (get_time() - last_drop_time >= drop_interval) {
                if (can_place(current_piece.row + 1, current_piece.col, current_piece.grid)) {
                    current_piece.row++;
                    last_drop_time = get_time();
                }
                else {
                    int i = 0;
                    while (i < 4) {
                        int j = 0;
                        while (j < 4) {
                            if (current_piece.grid[i][j] != 0) {
                                board[current_piece.row + i][current_piece.col + j] = current_piece.type + 1;
                            }
                            j++;
                        }
                        i++;
                    }
                    int cleared = clear_lines();
                    if (cleared > 0 && cleared < 4) {
                        score += (cleared * 200) - 100;
                        cout << "Score: " << score << endl;
                    }
                    else if (cleared == 4){
                        score += 800;
                        cout << "Score: " << score << endl;
                    }
                    spawn_piece(current_piece);
                    
                    if (!can_place(current_piece.row, current_piece.col, current_piece.grid)) {
                        cout << "Game Over! Final Score: " << score << endl;
                        state = 3;
                    }
    
                    last_drop_time = get_time();
                }
            }
            
            if (is_key_pressed('A') || is_key_pressed(263)) {
                if (can_place(current_piece.row, current_piece.col - 1, current_piece.grid)) {
                    current_piece.col--;
                }
            }
    
            if (is_key_pressed('D') || is_key_pressed(262)) {
                if (can_place(current_piece.row, current_piece.col + 1, current_piece.grid)) {
                    current_piece.col++;
                }
            }
    
    
            if (is_key_pressed('W') || is_key_pressed(265)) {
                rotate(current_piece);
            }
    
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
    
        }
        else if (state == 2){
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

            draw_text(img, "PAUSED", 182, 100, 5, 255, 255, 255);
            draw_rect(img, 140, 280, 200, 50, 40, 180, 90);
            draw_text(img, "RESUME", 194, 295, 4, 255, 255, 255);

            if (is_clicked(140, 280, 200, 50) || is_key_pressed(256)) {
                state = 1;
                last_drop_time = get_time();
            }
        }
        else if (state == 3) {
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

            draw_text(img, "GAME OVER", 152, 100, 5, 255, 255, 255);
            draw_rect(img, 140, 280, 200, 50, 40, 180, 90);
            draw_text(img, "RETRY", 202, 295, 4, 255, 255, 255);

            if (is_clicked(140, 280, 200, 50) || is_key_pressed(257)) {
                int row = 0;
                while (row < 20) {
                    int col = 0;
                    while (col < 10) {
                        board[row][col] = 0;
                        col++;
                    }
                    row++;
                }
                score = 0;
                spawn_piece(current_piece);
                last_drop_time = get_time();
                state = 1;
            }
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
