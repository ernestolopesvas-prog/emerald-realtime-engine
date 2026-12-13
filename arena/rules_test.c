#include <assert.h>
#include <stdio.h>
#include "combat.h"

/* Isolate timing and boundaries from the AI's approach. */
static void setup(struct Duel *d, int distance)
{
    DuelReset(d);
    d->rival.pos.x = d->player.pos.x + distance*256;
    d->rival.phase = RECOVER;
    d->rival.ticks = 8;
}

int main(void)
{
    struct Duel d;
    int i;
    setup(&d, 16);
    DuelStep(&d, 1, 0, 0);
    assert(d.player.pos.x == 72*256);
    DuelStep(&d, 1, 1, 0);
    assert(d.player.pos.x == 72*256 && d.player.pos.y == 80*256+181);

    setup(&d, 24);
    DuelStep(&d, 0, 0, 1);
    for (i=0; i<9; i++) {
        assert(d.player.phase == WINDUP && d.rival.hp == LIFE);
        DuelStep(&d, 0, 0, 0);
    }
    for (i=0; i<5; i++) {
        assert(d.player.phase == STRIKE && d.rival.hp == LIFE-1);
        DuelStep(&d, 0, 0, 1);
    }
    for (i=0; i<23; i++) {
        assert(d.player.phase == RECOVER);
        DuelStep(&d, 0, 0, 0);
    }
    assert(d.player.phase == READY);

    for (i=30; i<=31; i++) {
        setup(&d, i);
        d.player.phase = STRIKE;
        d.player.ticks = 5;
        DuelStep(&d, 0, 0, 0);
        assert(d.rival.hp == LIFE-(i == REACH));
    }
    setup(&d, 20);
    d.player.phase = d.rival.phase = STRIKE;
    d.player.ticks = d.rival.ticks = 5;
    d.player.hp = d.rival.hp = 1;
    DuelStep(&d, 0, 0, 0);
    assert(d.result == DRAW && !d.player.hp && !d.rival.hp);
    puts("OK collision, slide, phases, reach, single hit, draw");
}
