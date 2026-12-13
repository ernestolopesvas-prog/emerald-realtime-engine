#include "motion.h"

static int limit(int value, int size)
{
    if (value < 8 * 256)
        return 8 * 256;
    if (value > (size - 8) * 256)
        return (size - 8) * 256;
    return value;
}

void ArenaReset(struct ArenaPosition *p)
{
    p->x = 120 * 256;
    p->y = 80 * 256;
}

void ArenaStep(struct ArenaPosition *p, int dx, int dy)
{
    int speed = dx && dy ? 181 : 256;
    p->x = limit(p->x + dx * speed, 240);
    p->y = limit(p->y + dy * speed, 160);
}
