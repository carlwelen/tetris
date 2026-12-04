#include "highscore_menu.h"

void highscore_menu_begin(HighScoreMenu *menu, uint32_t score,
                         bool button_pressed, uint32_t ticks)
{
    menu->screen = HIGHSCORE_GAME_OVER;
    menu->score = score;
    for (int i = 0; i < HIGHSCORE_INITIALS; i++) {
        menu->initials[i] = 'A';
    }
    menu->initials[HIGHSCORE_INITIALS] = '\0';
    menu->selected = 0;
    menu->inserted_rank = -1;
    menu->dirty = true;
    menu->stable_button = button_pressed;
    menu->candidate_button = button_pressed;
    menu->button_changed_at = ticks;
}

static bool confirm_pressed(HighScoreMenu *menu, bool pressed, uint32_t ticks)
{
    if (pressed != menu->candidate_button) {
        menu->candidate_button = pressed;
        menu->button_changed_at = ticks;
    }
    if (pressed != menu->stable_button
        && (uint32_t)(ticks - menu->button_changed_at)
            >= HIGHSCORE_DEBOUNCE_TICKS) {
        menu->stable_button = pressed;
        return pressed;
    }
    return false;
}

bool highscore_menu_update(HighScoreMenu *menu, HighScoreList *list,
                          char selected_letter, bool button_pressed,
                          uint32_t ticks)
{
    char letter = selected_letter >= 'A' && selected_letter <= 'Z'
        ? selected_letter : 'A';
    if (menu->screen == HIGHSCORE_ENTER_INITIALS
        && menu->initials[menu->selected] != letter) {
        menu->initials[menu->selected] = letter;
        menu->dirty = true;
    }

    if (!confirm_pressed(menu, button_pressed, ticks)) {
        return false;
    }

    switch (menu->screen) {
    case HIGHSCORE_GAME_OVER:
        menu->screen = highscore_qualifies(list, menu->score)
            ? HIGHSCORE_ENTER_INITIALS : HIGHSCORE_SHOW_LIST;
        menu->initials[0] = letter;
        break;
    case HIGHSCORE_ENTER_INITIALS:
        if (menu->selected + 1 < HIGHSCORE_INITIALS) {
            menu->selected++;
            menu->initials[menu->selected] = letter;
        } else {
            menu->inserted_rank = highscore_insert(list, menu->score, menu->initials);
            menu->screen = HIGHSCORE_SHOW_LIST;
        }
        break;
    case HIGHSCORE_SHOW_LIST:
        return true;
    }
    menu->dirty = true;
    return false;
}
