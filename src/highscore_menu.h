#ifndef HIGHSCORE_MENU_H
#define HIGHSCORE_MENU_H

#include "highscore.h"

/* The main program's hardware timer ticks every 100 ms. */
#define HIGHSCORE_DEBOUNCE_TICKS 2u

typedef enum {
    HIGHSCORE_GAME_OVER,
    HIGHSCORE_ENTER_INITIALS,
    HIGHSCORE_SHOW_LIST
} HighScoreScreen;

typedef struct {
    HighScoreScreen screen;
    uint32_t score;
    char initials[HIGHSCORE_INITIALS + 1];
    uint8_t selected;
    int inserted_rank;
    bool dirty;
    bool stable_button;
    bool candidate_button;
    uint32_t button_changed_at;
} HighScoreMenu;

/* A button held when the game ends must be released before it can confirm. */
void highscore_menu_begin(HighScoreMenu *menu, uint32_t score,
                         bool button_pressed, uint32_t ticks);

/* Poll from the main loop. Returns true only when the player requests a new game.
 * selected_letter comes from the switches. No hardware is accessed here.
 */
bool highscore_menu_update(HighScoreMenu *menu, HighScoreList *list,
                          char selected_letter, bool button_pressed,
                          uint32_t ticks);

#endif
