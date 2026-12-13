#ifndef LUME_COMBAT_H
#define LUME_COMBAT_H
#include "motion.h"

enum { READY, WINDUP, STRIKE, RECOVER };
enum { LIVE, WIN, LOSS, DRAW };
enum { LIFE = 5, REACH = 30 };

struct Fighter {
    struct ArenaPosition pos;
    int hp, phase, ticks, connected, hurt, walk, left;
};

struct Duel {
    struct Fighter player, rival;
    int result, clock, side;
};

void DuelReset(struct Duel *d);
void DuelStep(struct Duel *d, int dx, int dy, int attack);
#endif
