#include "life_game.h"

Board make_board(unsigned int width, unsigned int height) {
    Board b = {
        .height = height,
        .width = width,
    };

    return b;
}
