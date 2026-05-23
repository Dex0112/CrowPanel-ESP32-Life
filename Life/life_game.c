#include "life_game.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

void wrap_point(int* x, int* y, int w, int h) {
    *x = (*x % w + w) % w;
    *y = (*y % h + h) % h;
}

void randomize_board(Board* b, int seed) {
    srand(seed);

    for (int y = 0; y < b->height; y++) {
        for (int x = 0; x < b->width; x++) {
            b->grid[y][x] = rand() % 2;
        }
    }
}

// Format (fen inspired)
// /     | New Line
// a | alive
// 1...9 | blank spaces
void load_board_str(Board* b, char* str) {
    int x = 0;
    int y = 0;

    for (int i = 0; i < strlen(str); i++) {
        if (isdigit(str[i])) {
            x += str[i] - '0';
        } else if (str[i] == '/') {
            x = 0;
            y++;
        } else if (str[i] == 'a') {
            b->grid[y][x] = true;
            x++;
        }
    }
}

Board make_board(int width, int height) {
    Board b = {
        .height = height,
        .width = width,
        .steps = 0,
    };

    b.grid = malloc(sizeof(bool*) * height);

    for (int y = 0; y < height; y++) {
        b.grid[y] = malloc(sizeof(bool) * width);

        for (int x = 0; x < width; x++) {
            b.grid[y][x] = false;
        }
    }

    return b;
}

void clean_board(Board* board) {
    for (int i = 0; i < board->height; i++) {
        free(board->grid[i]);
    }
}

void simulation_step(Board* b) {
    bool** new_grid = malloc(sizeof(bool*) * b->height);

    for (int y = 0; y < b->height; y++) {
        new_grid[y] = malloc(sizeof(bool) * b->width);
    }

    for (int x = 0; x < b->width; x++) {
        for (int y = 0; y < b->height; y++) {
            int neighbors = 0;

            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (i == 0 && j == 0) continue;

                    int _x = x + i;
                    int _y = y + j;

                    wrap_point(&_x, &_y, b->width, b->height);

                    if (b->grid[_y][_x]) neighbors++;
                }
            }

            // Rules->
            // 1. Any live cell with fewer than two live neighbours dies, as if
            // by underpopulation.
            // 2. Any live cell with two or three live neighbours lives on to
            // the next generation.
            // 3. Any live cell with more than three live neighbours dies, as if
            // by overpopulation.
            // 4. Any dead cell with exactly three live neighbours becomes a
            // live cell, as if by reproduction.

            if (b->grid[y][x]) {
                new_grid[y][x] = (neighbors == 2 || neighbors == 3);
                continue;
            }

            new_grid[y][x] = neighbors == 3;
        }
    }

    clean_board(b);

    b->grid = new_grid;
    b->steps++;
}
