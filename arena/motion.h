#ifndef ARENA_MOTION_H
#define ARENA_MOTION_H

/* 32-bit signed coordinates, 8 fractional bits. Input axes in {-1,0,1}. */
struct ArenaPosition { int x, y; };

void ArenaReset(struct ArenaPosition *p);
void ArenaStep(struct ArenaPosition *p, int dx, int dy);
#endif
