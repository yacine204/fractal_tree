#include <stdlib.h>
#include <math.h>
#include <stdio.h>

#define PI 3.14159265359
#define H 600
#define W 900

unsigned char img[H][W][3];

void draw_line(int x0, int x1, int y0, int y1, unsigned char r, unsigned char g, unsigned char b) {
    int dx = abs(x0 - x1), dy = abs(y0 - y1);
    int sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1;
    int err = dx - dy;
    while (1) {
        if (x0 >= 0 && x0 < W && y0 >= 0 && y0 < H) {
            img[y0][x0][0] = r;
            img[y0][x0][1] = g;
            img[y0][x0][2] = b;
        }
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x0 += sx; }
        if (e2 <  dx) { err += dx; y0 += sy; }
    }
}

void tree(int x, int y, double angle, double len, int depth, int max_depth) {
    if (depth == 0 || len < 2) return;

    int x2 = x + (int)(cos(angle) * len);
    int y2 = y - (int)(sin(angle) * len);   

    unsigned char r, g, b;
    if (depth <= (int)(0.50*max_depth)) {
        r = 255; g = 0; b = 0;
    }else {
        r = 255; g = 255; b = 255;
    }

    draw_line(x, x2, y, y2, r, g, b);
    tree(x2, y2, angle + 0.4, len * 0.7, depth - 1, max_depth); 
    tree(x2, y2, angle - 0.4, len * 0.7, depth - 1, max_depth);  
}

int main() {
    int max_depth = 20;
    tree(W / 2, H - 50, PI / 2, 150, max_depth, max_depth);
    FILE *f = fopen("tree.ppm", "wb");
    fprintf(f, "P6\n%d %d\n255\n", W, H);
    fwrite(img, 1, sizeof(img), f);
    fclose(f);
    return 0;
}