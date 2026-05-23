#include <stdbool.h>

typedef struct {
    int width;
    int height;

    int steps;

    bool **grid;
} Board;

Board make_board(int width, int height);
void simulation_step(Board* b);
void load_board_str(Board *b, char *str);
void randomize_board(Board *b, int seed);
