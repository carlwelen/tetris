#ifndef IO_H
#define IO_H

#include <stdint.h>
#include <stdbool.h>

void display_score(uint32_t score);

int8_t get_horizontal_move(void);
bool is_fast_drop_on(void);
bool get_rotate(void);

/* Raw button state for the separately debounced highscore menu. */
bool is_button_pressed(void);
/* SW7--SW3 encode A=0 through Z=25; higher values select Z. */
char get_highscore_initial(void);

#endif
