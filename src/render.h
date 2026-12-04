#ifndef RENDER_H
#define RENDER_H

#include "vga.h"
#include "tetris.h"
#include "highscore_menu.h"

/* Rita en cell i tetris spelet */
void vga_draw_square_cell(int x, int y, color_t c);

void draw_board(const GameState *state);

void draw_board_border(color_t color);

void draw_current_piece(const GameState *state);

void draw_score_and_level(const GameState *state,
                          color_t foreground,
                          color_t background);

void draw_game_over(const GameState *state,
                    color_t foreground,
                    color_t background);

void draw_highscore_menu(const HighScoreMenu *menu, const HighScoreList *list,
                         color_t foreground, color_t background);

/* Bör användas istället för att draw direkt för den clearar frames */
void render_frame(GameState *state, color_t foreground, color_t background);

void render_invalidate(void);

#endif // RENDER_H
