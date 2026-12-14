#include "practice.h"

void PracticeStart(struct Practice *s, int pp)
{
    DuelReset(&s->duel);
    s->pp = pp;
    s->attempts = s->hits = s->frames = 0;
}

void PracticeStep(struct Practice *s, int dx, int dy, int attack)
{
    struct Fighter *p = &s->duel.player;
    int phase = p->phase, hp = s->duel.rival.hp;
    if (s->duel.result != LIVE)
        return;
    DuelStep(&s->duel, dx, dy, attack && s->pp > 0);
    if (phase != WINDUP && p->phase == WINDUP) {
        s->pp--;
        s->attempts++;
    }
    s->hits += hp - s->duel.rival.hp;
    s->frames++;
}
