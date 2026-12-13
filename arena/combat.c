#include "combat.h"

static void spawn(struct Fighter *f, int x, int left)
{
    ArenaReset(&f->pos);
    f->pos.x = x * 256;
    f->hp = LIFE;
    f->phase = READY;
    f->ticks = f->connected = f->hurt = f->walk = 0;
    f->left = left;
}

void DuelReset(struct Duel *d)
{
    spawn(&d->player, 72, 0);
    spawn(&d->rival, 168, 1);
    d->clock = d->result = 0;
    d->side = 1;
}

static int sign(int v)
{
    return (v > 0) - (v < 0);
}

static int near(int delta)
{
    return delta > -16*256 && delta < 16*256;
}

/* Resolve each axis separately so sliding along a body remains possible. */
static void move(struct Fighter *a, struct Fighter *b, int x, int y)
{
    int ox = a->pos.x, oy = a->pos.y;
    ArenaStep(&a->pos, x, y);
    if (near(a->pos.x - b->pos.x) && near(oy - b->pos.y))
        a->pos.x = ox;
    if (near(a->pos.x - b->pos.x) && near(a->pos.y - b->pos.y))
        a->pos.y = oy;
    a->walk = a->pos.x != ox || a->pos.y != oy ? (a->walk + 1) & 15 : 0;
    if (x)
        a->left = x < 0;
}

static int within(struct Fighter *a, struct Fighter *b, int radius)
{
    /* 1/16 px precision keeps squared distances inside a signed int. */
    int x = (a->pos.x >> 4) - (b->pos.x >> 4);
    int y = (a->pos.y >> 4) - (b->pos.y >> 4);
    return x*x + y*y <= radius*radius*256;
}

static void advance(struct Fighter *a, int cpu)
{
    if (a->hurt)
        a->hurt--;
    if (a->phase == READY || --a->ticks)
        return;
    if (a->phase == WINDUP) {
        a->phase = STRIKE;
        a->ticks = 5;
    } else if (a->phase == STRIKE) {
        a->phase = RECOVER;
        a->ticks = cpu ? 52 : 23;
    } else {
        a->phase = READY;
    }
}

static void prepare(struct Fighter *a, int frames)
{
    a->phase = WINDUP;
    a->ticks = frames;
    a->connected = a->walk = 0;
}

static void think(struct Duel *d)
{
    struct Fighter *a = &d->rival, *b = &d->player;
    int x = sign((b->pos.x >> 8) - (a->pos.x >> 8));
    int y = sign((b->pos.y >> 8) - (a->pos.y >> 8));
    if (a->phase == READY) {
        if (within(a, b, 24)) {
            prepare(a, 28);
            d->side = -d->side;
            a->left = x < 0;
        } else if (d->clock & 3) {
            move(a, b, x, y);
        }
    } else if (a->phase == RECOVER) {
        if (a->ticks > 28 && !within(a, b, 48))
            a->walk = 0;
        else if (a->ticks > 28)
            move(a, b, -x, -y);
        else if (a->ticks > 8)
            move(a, b, -y*d->side, x*d->side);
        else
            a->walk = 0;
    }
}

static int connects(struct Fighter *a, struct Fighter *b)
{
    return a->phase == STRIKE && !a->connected && within(a, b, REACH);
}

static void damage(struct Fighter *a, struct Fighter *b)
{
    int i, x = sign(b->pos.x - a->pos.x), y = sign(b->pos.y - a->pos.y);
    a->connected = 1;
    b->hp--;
    b->hurt = 12;
    for (i = 0; i < 5; i++)
        move(b, a, x, y);
}

void DuelStep(struct Duel *d, int dx, int dy, int attack)
{
    struct Fighter *p = &d->player, *r = &d->rival;
    int hit, counter;
    if (d->result)
        return;
    d->clock = (d->clock + 1) & 255;
    advance(p, 0);
    advance(r, 1);
    if (p->phase == READY && attack)
        prepare(p, 9);
    if (p->phase == READY || p->phase == RECOVER)
        move(p, r, dx, dy);
    think(d);
    /* Sample both contacts before either impulse changes the distance. */
    hit = connects(p, r);
    counter = connects(r, p);
    if (hit)
        damage(p, r);
    if (counter)
        damage(r, p);
    if (!p->hp || !r->hp)
        d->result = !p->hp ? (r->hp ? LOSS : DRAW) : WIN;
}
