#include <stdint.h>
#include "tetris.h"
#include "IO.h"
#include "vga.h"
#include "render.h"
#include "tetris.h"

#define FOREGROUND_COLOR ((color_t)0xFF)
#define BACKGROUND_COLOR ((color_t)0x00)

#define TIMER_BASE    0x04000020

uint16_t seed_counter = 0; // för att spelet inte ska börja med samma block sekvens varje gång
static volatile uint32_t timer_ticks = 0;

// kollar om cause är 16 (timern) för att hantera gravitation
void handle_interrupt(unsigned cause) {
    if (cause == 16) {
        volatile uint32_t *timer_status = (volatile uint32_t *)TIMER_BASE;
        *timer_status = 0; // kvitera timerns flagga
        timer_ticks++;
    }
}

void handle_exception(unsigned epc, unsigned cause) {
    (void)epc;
    (void)cause;
}

extern void enable_interrupt(void);

static void timer_init(void) {
    volatile uint32_t *timer_status  = (volatile uint32_t *)(TIMER_BASE + 0x00);
    volatile uint32_t *timer_control = (volatile uint32_t *)(TIMER_BASE + 0x04);
    volatile uint32_t *timer_periodl = (volatile uint32_t *)(TIMER_BASE + 0x08);
    volatile uint32_t *timer_periodh = (volatile uint32_t *)(TIMER_BASE + 0x0C);

    *timer_status = 0;

    // 100 ms på 30 MHz: 2,999,999 cykler = 0x002DC6BF
    *timer_periodl = 0xC6BF;
    *timer_periodh = 0x002D;

    // START (bit 2) | CONT (bit 1) | ITO (bit 0)
    *timer_control = 0x7; // 0b111

    enable_interrupt();
}

static uint32_t gravity_ticks_for_level(uint8_t level) {
    // 1 tick = 100 ms. Level 1 = 800 ms, sedan snabbare ned till 100 ms
    if (level < 9) {
        return (uint32_t)(9 - level);
    }
    return 1;
}

int main(void) {
    GameState game;
    uint32_t last_score;
    uint32_t last_irq_ticks = 0;
    uint32_t gravity_counter = 0;

    vga_init();
    render_invalidate();

    tetris_init(&game);
    last_score = game.score;
    display_score(game.score);
    render_frame(&game, FOREGROUND_COLOR, BACKGROUND_COLOR);

    timer_init();

    while (1) {
        if (!game.game_over) {
            int8_t dx = get_horizontal_move();
            if (dx != 0) {
                tetris_move_horizontal(&game, dx);
            }

            if (get_rotate()) {
                tetris_rotate(&game);
            }

            uint32_t current_ticks = timer_ticks;
            if (current_ticks != last_irq_ticks) {
                gravity_counter += (current_ticks - last_irq_ticks);
                last_irq_ticks = current_ticks;

                uint32_t threshold = is_fast_drop_on()
                    ? 1u
                    : gravity_ticks_for_level(game.level);

                if (gravity_counter >= threshold) {
                    gravity_counter = 0;
                    if (is_fast_drop_on()) {
                        tetris_fast_drop(&game);
                    } else {
                        tetris_tick(&game);
                    }
                }
            }

            if (game.score != last_score) {
                display_score(game.score);
                last_score = game.score;
            }
        }
        else {
                if(get_rotate()) {
                    tetris_seed(seed_counter);
                    tetris_init(&game);
                    last_score = game.score;
                    display_score(game.score);
                    gravity_counter = 0;
                    last_irq_ticks = timer_ticks;
                    get_horizontal_move();
                }
            }
        seed_counter++;
        render_frame(&game, FOREGROUND_COLOR, BACKGROUND_COLOR);
    }

    return 0;
}
