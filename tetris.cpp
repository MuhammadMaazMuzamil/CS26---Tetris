// Roll Number: BSCS-26052
#include "picture.h"
#include "helper.h"
#include <cstdlib>
#include <fstream>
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
    if (current_piece.type == 4) {
        return;
    }

    int rotated[4][4] = {0};
    int size =  3;
    if (current_piece.type == 0) {
        size = 4;
    }

    int i = 0;
    while (i < size) {
        int j = 0;
        while (j < size) {
            rotated[j][size - 1 - i] = current_piece.grid[i][j];
            j++;
        }
        i++;
    }

    int shift = 0;
    if (!can_place(current_piece.row, current_piece.col, rotated)) {
        if (can_place(current_piece.row, current_piece.col - 1, rotated)) {
            shift = -1;
        }
        else if (can_place(current_piece.row, current_piece.col + 1, rotated)) {
            shift = 1;
        }
        else if (can_place(current_piece.row, current_piece.col - 2, rotated)) {
            shift = -2;
        }
        else if (can_place(current_piece.row, current_piece.col + 2, rotated)) {
            shift = 2;
        }
        else {
            return;
        }
    }

    current_piece.col += shift;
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

int find_full_lines(int rows[4]) {
    int count = 0;
    int row = 19;
    while (row >= 0 && count < 4) {
        bool full = true;
        int col = 0;
        while (col < 10) {
            if (board[row][col] == 0) {
                full = false;
                break;
            }
            col++;
        }
        if (full) {
            rows[count] = row;
            count++;
        }
        row--;
    }
    return count;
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

void draw_board(Picture& img) {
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

void draw_ghost(Picture& img, Piece& p) {
    int ghost_row = p.row;
    while (can_place(ghost_row + 1, p.col, (int(*)[4])p.grid)) {
        ghost_row++;
    }
    
    int colors[7][3] = {{255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {255, 255, 0}, {255, 165, 0}, {128, 0, 128}, {0, 255, 255}};
    int r = colors[p.type][0];
    int g = colors[p.type][1];
    int b = colors[p.type][2];

    int i = 0;
    while (i < 4) {
        int j = 0;
        while (j < 4) {
            if (p.grid[i][j] != 0) {
                int x = (p.col + j) * 30;
                int y = (ghost_row + i) * 30;
                draw_rect(img, x + 1, y + 1, 28, 2, r, g, b);
                draw_rect(img, x + 1, y + 27, 28, 2, r, g, b);
                draw_rect(img, x + 1, y + 1, 2, 28, r, g, b);
                draw_rect(img, x + 27, y + 1, 2, 28, r, g, b);
            }
            j++;
        }
        i++;
    }
}

void draw_piece(Picture& img, const Piece& p) {
    int i = 0;
    while (i < 4) {
        int j = 0;
        while (j < 4) {
            if (p.grid[i][j] != 0) {
                draw_cell(img, p.row + i, p.col + j, p.type + 1);
            }
            j++;
        }
        i++;
    }
}

void lock_piece(const Piece& p) {
    int i = 0;
    while (i < 4) {
        int j = 0;
        while (j < 4) {
            if (p.grid[i][j] != 0) {
                board[p.row + i][p.col + j] = p.type + 1;
            }
            j++;
        }
        i++;
    }
}

void int_to_text(int num, char text[]) {
    if (num == 0) {
        text[0] = '0';
        text[1] = '\0';
        return;
    }

    char temp[16];
    int len = 0;
    while (num > 0) {
        temp[len] = (num % 10) + '0';
        num /= 10;
        len++;
    }

    int i = 0;
    while (i < len) {
        text[i] = temp[len - 1 - i];
        i++;
    }
    text[len] = '\0';
} 

int load_high_score() {
    ifstream ip("highscore.txt");
    int hs = 0;
    if (ip) {
        ip >> hs;
        ip.close();
    }
    return hs;
}

void save_high_score(int hs) {
    ofstream op("highscore.txt");
    if (op) {
        op << hs;
        op.close();
    }
}

void draw_hud(Picture& img, int score, int high_score, Piece& next_piece, int level) {
    draw_rect(img, 300, 0, 180, 600, 25, 25, 30);
    draw_rect(img, 300, 0, 2, 600, 100, 100, 120);

    draw_text(img, "NEXT", 352, 60, 4, 200, 200, 220);
    draw_rect(img, 330, 95, 120, 120, 15, 15, 20);

    int colors[7][3] = {{255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {255, 255, 0}, {255, 165, 0}, {128, 0, 128}, {0, 255, 255}};
    
    int x = 352;
    int y = 130;
    if (next_piece.type == 0) {
        x = 340;
        y = 117;
    }
    else if (next_piece.type == 4) {
        x = 340;
        y = 130;
    }
    int i = 0;
    while (i < 4) {
        int j = 0;
        while (j < 4) {
            if (next_piece.grid[i][j] != 0) {
                draw_rect(img, x + j * 25, y + i * 25, 24, 24, colors[next_piece.type][0], colors[next_piece.type][1], colors[next_piece.type][2]);
            }
            j++;
        }
        i++;
    }

    draw_text(img, "SCORE", 315, 255, 3, 200, 200, 220);
    char score_text[16];
    int_to_text(score, score_text);
    draw_text(img, score_text, 390, 255, 3, 255, 255, 255);

    draw_text(img, "BEST", 315, 295, 3, 200, 200, 220);
    char best_text[16];
    int_to_text(high_score, best_text);
    draw_text(img, best_text, 390, 295, 3, 255, 215, 0);

    draw_text(img, "LEVEL", 315, 335, 3, 200, 200, 220);
    char level_text[16];
    int_to_text(level, level_text);
    draw_text(img, level_text, 390, 335, 3, 0, 255, 255);

    draw_rect(img, 315, 385, 150, 1, 70, 70, 85);
    draw_text(img, "A/<- LEFT", 320, 410, 3, 160, 160, 175);
    draw_text(img, "D/-> RIGHT", 320, 435, 3, 160, 160, 175);
    draw_text(img, "S/| SPEED UP", 320, 460, 3, 160, 160, 175);
    draw_text(img, "W/^ ROTATE", 320, 485, 3, 160, 160, 175);
    draw_text(img, "SPC INS DROP", 320, 510, 3, 160, 160, 175);
    draw_text(img, "ESC PAUSE", 320, 535, 3, 160, 160, 175);
    draw_text(img, "Q QUIT", 320, 560, 3, 160, 160, 175);
    
}

void reset_game(Piece& current_piece, Piece& next_piece, int& score, double& last_drop_time, int& state, bool& new_best, int& lines_cleared, int& level, int& clearing_count) {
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
    new_best = false;
    spawn_piece(current_piece);
    spawn_piece(next_piece);
    last_drop_time = get_time();
    state = 1;
    lines_cleared = 0;
    level = 1;
    clearing_count = 0;
}

int main() {
    int score = 0;
    int high_score = load_high_score();
    int lines_cleared = 0;
    int level = 1;

    img.W = 480;
    img.H = 600;

    Piece current_piece;
    Piece next_piece;
    double last_drop_time = get_time();
    double drop_interval = 0.5;
    bool seeded = false;
    bool new_best = false;
    double move_time = 0;

    int clearing_rows[4];
    int clearing_count = 0;
    double clear_timer = 0;
    int clear_origin_col = 5;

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
                spawn_piece(next_piece);
                last_drop_time = get_time();
                seeded = true;
            }

            if (is_key_pressed(256)) {
                state = 2;
            }

            if (clearing_count > 0) {
                clear_screen(img, 0, 0, 0);
                draw_board(img);
                draw_hud(img, score, high_score, next_piece, level);
                double progress = 1.0 - (clear_timer - get_time()) / 0.25;
                if (progress < 0) {
                    progress = 0;
                }
                if (progress > 1) {
                    progress = 1;
                }
                int spread = (int)(progress * 10);
                int left = clear_origin_col - spread;
                int right = clear_origin_col + spread;
                if (left < 0) {
                    left = 0;
                }
                if (right > 9) {
                    right = 9;
                }
                int k = 0;
                while (k < clearing_count) {
                    draw_rect(img, left * 30, clearing_rows[k] * 30, (right - left + 1) * 30, 30, 0, 0, 0);
                    k++;
                }
                if (get_time() >= clear_timer) {
                    int cleared = clear_lines();
                    if (cleared > 0 && cleared < 4) {
                        score += ((cleared * 200) - 100) * level;
                    }
                    else if (cleared == 4) {
                        score += 800 * level;
                    }
                    if (score > high_score) {
                        high_score = score;
                        save_high_score(high_score);
                        new_best = true;
                    }
                    lines_cleared += cleared;
                    level = 1 + (lines_cleared / 5);
                    clearing_count = 0;
                    current_piece = next_piece;
                    spawn_piece(next_piece);
                    if (!can_place(current_piece.row, current_piece.col, current_piece.grid)) {
                        state = 3;
                    }
                    last_drop_time = get_time();
                }
                continue;
            }
    
            if (is_key_pressed('S') || is_key_pressed(264) || is_key_down('S') || is_key_down(264)) {
                drop_interval = 0.05;
            } 
            else {
                drop_interval = 0.5 - (level - 1) * 0.05;
                if (drop_interval < 0.08) {
                    drop_interval = 0.08;
                }
            }
    
            if (get_time() - last_drop_time >= drop_interval) {
                if (can_place(current_piece.row + 1, current_piece.col, current_piece.grid)) {
                    current_piece.row++;
                    last_drop_time = get_time();
                }
                else {
                    lock_piece(current_piece);
                    clearing_count = find_full_lines(clearing_rows);
                    if (clearing_count > 0) {
                        clear_timer = get_time() + 0.25;
                        clear_origin_col = current_piece.col + 1;
                        if (clear_origin_col < 0) {
                            clear_origin_col = 0;
                        }
                        if (clear_origin_col > 9) {
                            clear_origin_col = 9;
                        }
                    }
                    else {
                        current_piece = next_piece;
                        spawn_piece(next_piece);
                        if (!can_place(current_piece.row, current_piece.col, current_piece.grid)) {
                            state = 3;
                        }
                        last_drop_time = get_time();
                    }
                }
            }
            
            int direction = 0;
            if (is_key_pressed('A') || is_key_pressed(263)) {
                direction = -1;
            }
            else if (is_key_pressed('D') || is_key_pressed(262)) {
                direction = 1;
            }

            if (direction != 0) {
                if (can_place(current_piece.row, current_piece.col + direction, current_piece.grid)) {
                    current_piece.col += direction;
                }
                move_time = get_time() + 0.15;
            }
            else if (get_time() >= move_time) {
                if (is_key_down('A') || is_key_down(263)) {
                    direction = -1;
                }
                else if (is_key_down('D') || is_key_down(262)) {
                    direction = 1;
                }

                if (direction != 0 && can_place(current_piece.row, current_piece.col + direction, current_piece.grid)) {
                    current_piece.col += direction;
                }
                move_time = get_time() + 0.05;
            }
    
    
            if (is_key_pressed('W') || is_key_pressed(265)) {
                rotate(current_piece);
            }

            if (is_key_pressed(32)) {
                while (can_place(current_piece.row + 1, current_piece.col, current_piece.grid)) {
                    current_piece.row++;
                }
                last_drop_time = get_time() - drop_interval;
            }
    
            clear_screen(img, 0, 0, 0);
            draw_board(img);
            draw_hud(img, score, high_score, next_piece, level);
            draw_ghost(img, current_piece);
            draw_piece(img, current_piece);
    
        }
        else if (state == 2){
            clear_screen(img, 0, 0, 0);
            draw_board(img);
            draw_hud(img, score, high_score, next_piece, level);
            draw_piece(img, current_piece);

            draw_rect(img, 118, 78, 244, 344, 120, 120, 140);
            draw_rect(img, 120, 80, 240, 340, 20, 20, 25);
            
            draw_text(img, "PAUSED", 182, 110, 5, 255, 255, 255);

            draw_rect(img, 140, 200, 200, 50, 40, 180, 90);
            draw_text(img, "RESUME", 194, 215, 4, 255, 255, 255);

            draw_rect(img, 140, 270, 200, 50, 210, 140, 40);
            draw_text(img, "RESTART", 186, 285, 4, 255, 255, 255);

            draw_rect(img, 140, 340, 200, 50, 190, 55, 55);
            draw_text(img, "QUIT", 210, 355, 4, 255, 255, 255);

            if (is_clicked(140, 200, 200, 50) || is_key_pressed(256)) {
                state = 1;
                last_drop_time = get_time();
            }
            
            if (is_clicked(140, 270, 200, 50)) {
                reset_game(current_piece, next_piece, score, last_drop_time, state, new_best, lines_cleared, level, clearing_count);
            }

            if (is_clicked(140, 340, 200, 50)) {
                close_display();
            }
        }
        else if (state == 3) {
            clear_screen(img, 0, 0, 0);
            draw_board(img);
            draw_hud(img, score, high_score, next_piece, level);

            draw_rect(img, 118, 78, 244, 344, 120, 120, 140);
            draw_rect(img, 120, 80, 240, 340, 20, 20, 25);

            draw_text(img, "GAME OVER", 152, 105, 5, 255, 255, 255);

            if (new_best) {
                draw_text(img, "NEW BEST!", 186, 160, 3, 255, 215, 0);
            }

            char final_score[16];
            int_to_text(score, final_score);
            draw_text(img, "SCORE:", 168, 195, 3, 200, 200, 220);
            draw_text(img, final_score, 250, 195, 3, 255, 255, 255);

            draw_rect(img, 140, 240, 200, 50, 40, 180, 90);
            draw_text(img, "RETRY", 202, 255, 4, 255, 255, 255);

            draw_rect(img, 140, 310, 200, 50, 190, 55, 55);
            draw_text(img, "QUIT", 210, 325, 4, 255, 255, 255);

            if (is_clicked(140, 240, 200, 50) || is_key_pressed(257)) {
                reset_game(current_piece, next_piece, score, last_drop_time, state, new_best, lines_cleared, level, clearing_count);
            }

            if (is_clicked(140, 310, 200, 50)) {
                close_display();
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
