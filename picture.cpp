// Roll Number: BSCS-26052
#include "picture.h"

void clear_screen(Picture& img, unsigned char r, unsigned char g, unsigned char b) {
    int row = 0;
    while (row < img.H) {
        int col = 0;
        while (col < img.W) {
            img.pic[row][col][0] = r;
            img.pic[row][col][1] = g;
            img.pic[row][col][2] = b;
            col++;
        }
        row++;
    }
}

void draw_cell(Picture& img, int row, int col, int colorId) {
    if (row < 0 || row >= 20 || col < 0 || col >= 10) {
        return;
    }
    unsigned char r = 0, g = 0, b = 0;
    if (colorId == 1){
        r = 255; g = 0; b = 0;
    } 
    else if (colorId == 2) {
        r = 0; g = 255; b = 0;
    } 
    else if (colorId == 3) {
        r = 0; g = 0; b = 255;
    } 
    else if (colorId == 4) {
        r = 255; g = 255; b = 0;
    } 
    else if (colorId == 5) {
        r = 255; g = 165; b = 0;
    } 
    else if (colorId == 6) {
        r = 128; g = 0; b = 128;
    } 
    else if (colorId == 7) {
        r = 0; g = 255; b = 255;
    }
    else {
        r = 0; g = 0; b = 0;
    }

    row = row * 30;
    col = col * 30;
    int i = 0;
    while (i < 30) {
        int j = 0;
        while (j < 30) {
            if (row + i < img.H && col + j < img.W) {
                if (i == 0 || i == 29 || j == 0 || j == 29) {
                    img.pic[row + i][col + j][0] = 30;
                    img.pic[row + i][col + j][1] = 30;
                    img.pic[row + i][col + j][2] = 35;
                }
                else {
                    img.pic[row + i][col + j][0] = r;
                    img.pic[row + i][col + j][1] = g;
                    img.pic[row + i][col + j][2] = b;
                }
            }
            j++;
        }
        i++;
    }
}

void draw_rect(Picture& img, int x, int y, int w, int h, int r, int g, int b) {
    int i = y;
    while (i < y + h) {
        if (i >= 0 && i < img.H) {
            int j = x;
            while (j < x + w) {
                if (j >= 0 && j < img.W) {
                    img.pic[i][j][0] = r;
                    img.pic[i][j][1] = g;
                    img.pic[i][j][2] = b;
                }
                j++;
            }
        }
        i++;
    }
}
