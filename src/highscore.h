#ifndef HIGHSCORE_H
#define HIGHSCORE_H

#include <stdbool.h>
#include <stdint.h>

#define HIGHSCORE_CAPACITY 5
#define HIGHSCORE_INITIALS 3

typedef struct {
    uint32_t score;
    char initials[HIGHSCORE_INITIALS + 1];
} HighScoreEntry;

typedef struct {
    HighScoreEntry entries[HIGHSCORE_CAPACITY];
    uint8_t count;
} HighScoreList;

/* Initialise once at program startup, not at each new game. */
void highscore_init(HighScoreList *list);
bool highscore_qualifies(const HighScoreList *list, uint32_t score);

/* Returns the inserted rank (0--4), or -1 if the score does not qualify.
 * Equal scores stay in submission order. Initials are stored as three A--Z letters.
 */
int highscore_insert(HighScoreList *list, uint32_t score, const char *initials);

#endif
