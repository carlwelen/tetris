#include "vga.h"
#include <stdint.h>
#include "render.h"
#include "tetris.h"

#define CELL_SIZE 10
#define BOARD_LEFT 20
#define BOARD_TOP 20

#define BORDER_THICKNESS 2

void vga_draw_square_cell(int x, int y, color_t c)
{
    vga_fill_rect(((x) * CELL_SIZE)+BOARD_LEFT, ((y) * CELL_SIZE)+BOARD_TOP, CELL_SIZE, CELL_SIZE, c);
}

void draw_board(const GameState *game_state){
    for(int y = 0; y < BOARD_HEIGHT; y++){
        for(int x = 0; x < BOARD_WIDTH; x++){
            /* läs av *gamestate */
            int cell_value = game_state->board[y][x];
            /* välj färg */
            color_t cell_color;
            switch(cell_value){
                case 0:
                    cell_color = 0;
                    break;
                case 1:
                    cell_color = 1;
                    break;
                case 2:
                    cell_color = 2;
                    break;
                case 3:
                    cell_color = 3;
                    break;
                case 4:
                    cell_color = 4;
                    break;
                case 5:
                    cell_color = 5;
                    break;
                case 6:
                    cell_color = 6;
                    break;
                case 7:
                    cell_color = 7;
                    break;
                default:
                    cell_color = 0;
                    break;
            }
            /* rita cellen */
            vga_draw_square_cell(x, y, cell_color);
        }
    }  
}

void draw_board_border(color_t color)
{
    const int width = BOARD_WIDTH * CELL_SIZE;
    const int height = BOARD_HEIGHT * CELL_SIZE;
    const int thickness = BORDER_THICKNESS;

    /* Vänster */
    vga_fill_rect(
        BOARD_LEFT - thickness,
        BOARD_TOP,
        thickness,
        height,
        color
    );

    /* Höger */
    vga_fill_rect(
        BOARD_LEFT + width,
        BOARD_TOP,
        thickness,
        height,
        color
    );

    /* Toppen med hörnen inkluderade*/
    vga_fill_rect(
        BOARD_LEFT - thickness,
        BOARD_TOP - thickness,
        width + 2 * thickness,
        thickness,
        color
    );

    /* Botten med hörnen inkluderade */
    vga_fill_rect(
        BOARD_LEFT - thickness,
        BOARD_TOP + height,
        width + 2 * thickness,
        thickness,
        color
    );
}