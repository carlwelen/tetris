#ifndef IO_H
#define IO_H

#include <stdint.h>
#include <stdbool.h>

void display_score(uint32_t score);

int8_t get_horizontal_move(void);
bool is_fast_drop_on(void);
bool get_rotate();

#endif