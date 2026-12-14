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