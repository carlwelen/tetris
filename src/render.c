#include "vga.h"
#include <stdint.h>
#include "render.h"
#include "tetris.h"

#define CELL_SIZE 10
#define BOARD_LEFT 20
#define BOARD_TOP 20

#define DIGIT_WIDTH 10
#define DIGIT_HEIGHT 18
#define DIGIT_GAP 4

#define BORDER_THICKNESS 2

static uint8_t previous_cells[BOARD_HEIGHT][BOARD_WIDTH];
static bool previous_frame_valid = false;
static bool previous_game_over;
static uint32_t previous_score;
static uint8_t previous_level;
static color_t previous_foreground;
static color_t previous_background;

void vga_draw_square_cell(int x, int y, color_t c)
{
    vga_fill_rect(((x) * CELL_SIZE)+BOARD_LEFT, ((y) * CELL_SIZE)+BOARD_TOP, CELL_SIZE, CELL_SIZE, c);
}

void draw_board(const GameState *state){
    for(int y = 0; y < BOARD_HEIGHT; y++){
        for(int x = 0; x < BOARD_WIDTH; x++){
            /* läs av *gamestate */
            int cell_value = state->board[y][x];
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

void draw_current_piece(const GameState *state){
    Piece p = state->current;
    for(int r = 0; r < 4; r++){
        for(int c = 0; c < 4; c++){
            if(shape_has_block(p.type, p.rotation, r, c)){
                int board_x = p.x + c;
                int board_y = p.y + r;
                if(board_y >= 0 && board_y < BOARD_HEIGHT && board_x >= 0 && board_x < BOARD_WIDTH){
                    vga_draw_square_cell(board_x, board_y, p.type);
                }
            }
        }
    }
}

/*
 * Bits 0–6 är segment a–g:
 *
 *     a
 *    ---
 * f |   | b
 *    ---   g
 * e |   | c
 *    ---
 *     d
 */
static const uint8_t DIGIT_MASKS[10] = {
    0x3F, /* 0: a b c d e f   */
    0x06, /* 1:   b c         */
    0x5B, /* 2: a b   d e   g */
    0x4F, /* 3: a b c d     g */
    0x66, /* 4:   b c     f g */
    0x6D, /* 5: a   c d   f g */
    0x7D, /* 6: a   c d e f g */
    0x07, /* 7: a b c         */
    0x7F, /* 8: a b c d e f g */
    0x6F  /* 9: a b c d   f g */
};

static void draw_digit(int x, int y, uint8_t digit, color_t color)
{
    if (digit > 9) {
        return;
    }

    uint8_t mask = DIGIT_MASKS[digit];

    /* Horizontella delar */
    if (mask & (1u << 0)) { /* a */
        vga_fill_rect(x + 2, y, 6, 2, color);
    }
    if (mask & (1u << 3)) { /* d */
        vga_fill_rect(x + 2, y + 16, 6, 2, color);
    }
    if (mask & (1u << 6)) { /* g */
        vga_fill_rect(x + 2, y + 8, 6, 2, color);
    }

    /* Vertikala delar */
    if (mask & (1u << 1)) { /* b */
        vga_fill_rect(x + 8, y + 2, 2, 6, color);
    }
    if (mask & (1u << 2)) { /* c */
        vga_fill_rect(x + 8, y + 10, 2, 6, color);
    }
    if (mask & (1u << 4)) { /* e */
        vga_fill_rect(x, y + 10, 2, 6, color);
    }
    if (mask & (1u << 5)) { /* f */
        vga_fill_rect(x, y + 2, 2, 6, color);
    }
}

/* Rita ett tal i en fast bredd. */
static void draw_number(int x, int y, uint32_t value, int places,
                        color_t foreground, color_t background)
{
    if (places <= 0) {
        return;
    }

    const int spacing = DIGIT_WIDTH + DIGIT_GAP;
    const int field_width = places * spacing - DIGIT_GAP;

    /* Rensa det gamla talet, inklusive eventuella överskottssiffror. */
    vga_fill_rect(x, y, field_width, DIGIT_HEIGHT, background);

    int position = places - 1;

    do {
        uint8_t digit = value % 10;

        draw_digit(x + position * spacing, y, digit, foreground);

        value /= 10;
        position--;
    } while (value != 0 && position >= 0);
}

static void draw_score(uint32_t score, color_t foreground, color_t background)
{
    const int panel_left =
        BOARD_LEFT + BOARD_WIDTH * CELL_SIZE + 20;

    draw_number(panel_left, BOARD_TOP, score, 10,
                foreground, background);
}

static void draw_level(uint8_t level, color_t foreground, color_t background)
{
    const int panel_left =
        BOARD_LEFT + BOARD_WIDTH * CELL_SIZE + 20;

    draw_number(panel_left, BOARD_TOP + 40, level, 3,
                foreground, background);
}

void draw_score_and_level(const GameState *state,
                          color_t foreground,
                          color_t background)
{
    draw_score(state->score, foreground, background);
    draw_level(state->level, foreground, background);
}

/*
 * Varje bokstav representeras av 7 rader med 5 pixlar vardera.
 * De lägsta fem bitarna beskriver pixeln.
 */
static const char LETTER_NAMES[] = "GAMEOVRSC";

static const uint8_t LETTER_ROWS[9][7] = {
    {14, 17, 16, 23, 17, 17, 14}, /* G */
    {14, 17, 17, 31, 17, 17, 17}, /* A */
    {17, 27, 21, 21, 17, 17, 17}, /* M */
    {31, 16, 16, 30, 16, 16, 31}, /* E */
    {14, 17, 17, 17, 17, 17, 14}, /* O */
    {17, 17, 17, 17, 17, 10,  4}, /* V */
    {30, 17, 17, 30, 20, 18, 17}, /* R */
    {15, 16, 16, 14,  1,  1, 30}, /* S */
    {14, 17, 16, 16, 16, 17, 14}  /* C */
};

/* Helper funktion för att rita text. */
static void draw_text(int x, int y, const char *text,
                      int scale, color_t color)
{
    while (*text != '\0') {
        int letter = -1;

        for (int i = 0; LETTER_NAMES[i] != '\0'; i++) {
            if (LETTER_NAMES[i] == *text) {
                letter = i;
                break;
            }
        }

        if (letter >= 0) {
            for (int row = 0; row < 7; row++) {
                uint8_t bits = LETTER_ROWS[letter][row];

                for (int column = 0; column < 5; column++) {
                    if (bits & (1u << (4 - column))) {
                        vga_fill_rect(
                            x + column * scale,
                            y + row * scale,
                            scale,
                            scale,
                            color
                        );
                    }
                }
            }
        }

        /* Spacing */
        x += 6 * scale;
        text++;
    }
}

void draw_game_over(const GameState *state,
                    color_t foreground,
                    color_t background)
{
    const int title_scale = 3;
    const int label_scale = 2;

    /* Ha mellanrum mellan tecken men inget efter det sista tecknet. */
    const int title_width = (9 * 6 - 1) * title_scale;
    const int label_width = (5 * 6 - 1) * label_scale;

    const int score_places = 10;
    const int score_width =
        score_places * (DIGIT_WIDTH + DIGIT_GAP) - DIGIT_GAP;

    vga_fill_rect(0, 0, VGA_WIDTH, VGA_HEIGHT, background);

    draw_text(
        (VGA_WIDTH - title_width) / 2,
        50,
        "GAME OVER",
        title_scale,
        foreground
    );

    draw_text(
        (VGA_WIDTH - label_width) / 2,
        105,
        "SCORE",
        label_scale,
        foreground
    );

    draw_number(
        (VGA_WIDTH - score_width) / 2,
        135,
        state->score,
        score_places,
        foreground,
        background
    );
}

/* Kalla på denna efter direkt ritning, skärmrensning eller ominitiering av VGA. */
void render_invalidate(void)
{
    previous_frame_valid = false;
}

// 8 bitars rbg332 färg lista för att få tydligare färger 
// https://roger-random.github.io/RGB332_color_wheel_three.js/
// finns för att hitta färgerna
static const color_t PIECE_COLORS[8] = {
    0x00, /* CELL_EMPTY */
    0x1F, /* PIECE_I (ljusblå) */
    0xFC, /* PIECE_O (gul) */
    0xA3, /* PIECE_T (lila) */
    0x1C, /* PIECE_S (grön) */
    0xE0, /* PIECE_Z (röd) */
    0x03, /* PIECE_J (blå) */
    0xEC  /* PIECE_L (orange) */
};

void render_frame(GameState *state, color_t foreground, color_t background)
{
    /* Om en annan skärm eller palett används, blir den sparade bilden oanvändbar. */
    bool full_redraw = !previous_frame_valid
        || state->game_over != previous_game_over
        || foreground != previous_foreground
        || background != previous_background;

    if (!full_redraw && !state->dirty) {
        return;
    }

    if (state->game_over) {
        if (full_redraw || state->score != previous_score) {
            draw_game_over(state, foreground, background);
        }
    } else {
        uint8_t cells[BOARD_HEIGHT][BOARD_WIDTH];

        /* Build the next image without changing the actual game board. */
        for (int y = 0; y < BOARD_HEIGHT; y++) {
            for (int x = 0; x < BOARD_WIDTH; x++) {
                cells[y][x] = state->board[y][x];
            }
        }

        Piece p = state->current;
        for (int r = 0; r < 4; r++) {
            for (int c = 0; c < 4; c++) {
                if (!shape_has_block(p.type, p.rotation, r, c)) {
                    continue;
                }

                int x = p.x + c;
                int y = p.y + r;
                if (x >= 0 && x < BOARD_WIDTH && y >= 0 && y < BOARD_HEIGHT) {
                    cells[y][x] = p.type;
                }
            }
        }

        if (full_redraw) {
            vga_fill_rect(0, 0, VGA_WIDTH, VGA_HEIGHT, background);
            draw_board_border(foreground);
        }

        for (int y = 0; y < BOARD_HEIGHT; y++) {
            for (int x = 0; x < BOARD_WIDTH; x++) {
                if (full_redraw || cells[y][x] != previous_cells[y][x]) {
                    
                    color_t color = cells[y][x] == CELL_EMPTY
                        ? background // hämtar färgen från färpaletten så att kontrast blir tydligare
                        : (cells[y][x] < 8 ? PIECE_COLORS[cells[y][x]] : foreground);
                    vga_draw_square_cell(x, y, color);
                }
                previous_cells[y][x] = cells[y][x];
            }
        }

        if (full_redraw || state->score != previous_score) {
            draw_score(state->score, foreground, background);
        }
        if (full_redraw || state->level != previous_level) {
            draw_level(state->level, foreground, background);
        }
    }

    previous_score = state->score;
    previous_level = state->level;
    previous_game_over = state->game_over;
    previous_foreground = foreground;
    previous_background = background;
    previous_frame_valid = true;
    state->dirty = false;
}
