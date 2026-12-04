#include "highscore.h"

void highscore_init(HighScoreList *list)
{
    list->count = 0;
    for (int i = 0; i < HIGHSCORE_CAPACITY; i++) {
        list->entries[i].score = 0;
        for (int c = 0; c <= HIGHSCORE_INITIALS; c++) {
            list->entries[i].initials[c] = '\0';
        }
    }
}

bool highscore_qualifies(const HighScoreList *list, uint32_t score)
{
    return list->count < HIGHSCORE_CAPACITY
        || score > list->entries[HIGHSCORE_CAPACITY - 1].score;
}

int highscore_insert(HighScoreList *list, uint32_t score, const char *initials)
{
    int rank = 0;
    while (rank < list->count && list->entries[rank].score >= score) {
        rank++;
    }
    if (rank == HIGHSCORE_CAPACITY) {
        return -1;
    }

    int last = list->count < HIGHSCORE_CAPACITY
        ? list->count : HIGHSCORE_CAPACITY - 1;
    for (int i = last; i > rank; i--) {
        list->entries[i] = list->entries[i - 1];
    }

    list->entries[rank].score = score;
    bool end = false;
    for (int i = 0; i < HIGHSCORE_INITIALS; i++) {
        char c = end ? '\0' : initials[i];
        if (c == '\0') {
            end = true;
        }
        if (c >= 'a' && c <= 'z') {
            c = (char)(c - 'a' + 'A');
        }
        list->entries[rank].initials[i] = c >= 'A' && c <= 'Z' ? c : 'A';
    }
    list->entries[rank].initials[HIGHSCORE_INITIALS] = '\0';

    if (list->count < HIGHSCORE_CAPACITY) {
        list->count++;
    }
    return rank;
}
