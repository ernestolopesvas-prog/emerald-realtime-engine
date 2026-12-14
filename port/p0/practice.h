#ifndef P0_PRACTICE_H
#define P0_PRACTICE_H
#include "combat.h"

struct Practice {
    struct Duel duel;
    int pp, attempts, hits, frames;
};

void PracticeStart(struct Practice *s, int pp);
void PracticeStep(struct Practice *s, int dx, int dy, int attack);
#endif
