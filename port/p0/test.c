#include "practice.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    struct Practice s;
    for (int i = 0; i < 100; ++i) {
        PracticeStart(&s, 1);
        PracticeStep(&s, 1, -1, 0);
        assert(s.duel.player.pos.x == 72*256 + 181);
        assert(s.duel.player.pos.y == 80*256 - 181);
        for (int j = 0; j < 120; ++j)
            PracticeStep(&s, 0, 0, 1);
        assert(!s.pp && s.attempts == 1 && !s.hits);
        PracticeStart(&s, 2);
        s.duel.rival.pos.x = s.duel.player.pos.x + 20*256;
        for (int j = 0; j < 15; ++j)
            PracticeStep(&s, 0, 0, 1);
        assert(s.pp == 1 && s.hits == 1 && s.duel.rival.hp == LIFE-1);
        for (int j = 0; j < 2000; ++j)
            PracticeStep(&s, 0, 0, 0);
        assert(s.duel.result == LOSS);
        int n = s.frames;
        PracticeStep(&s, 1, 1, 1);
        assert(s.frames == n && s.hits == 1);
    }
    puts("P0 core OK");
}
