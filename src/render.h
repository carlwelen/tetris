#ifndef RENDER_H
#define RENDER_H

#include "vga.h"
#include "tetris.h"

/* Rita en cell i tetris spelet */
void vga_draw_square_cell(int x, int y, color_t c);

void draw_board(const GameState *game_state);

#endif // RENDER_H