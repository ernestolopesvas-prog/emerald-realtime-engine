#include "combat.h"

typedef unsigned short u16;
#define REG(addr) (*(volatile u16 *)(addr))
#define DISPLAY REG(0x4000000)
#define LINE REG(0x4000006)
#define KEYS REG(0x4000130)
#define TIMER REG(0x4000100)
#define OAM ((volatile u16 *)0x7000000)
#define VIDEO 0x1444 /* BG2, OBJ, linear tiles, mode 4 */
extern const u16 title[], court[], hero[], colors[];

struct Trace {
    struct ArenaPosition pos;
    unsigned frames, playing, cycles, endLine;
    int rx, ry, hp, rivalHp, phase, rivalPhase, result, hurt, rivalHurt;
};
#define TRACE ((volatile struct Trace *)0x2000000)

static void upload(unsigned address, const u16 *src, int count)
{
    volatile u16 *out = (volatile u16 *)address;
    while (count--)
        *out++ = *src++;
}

static void obj(int id, int x, int y, int shape, int size, int tile, int bank, int flip)
{
    volatile u16 *o = OAM + 4*id;
    o[0] = (y & 255) | (shape << 14);
    o[1] = (x & 511) | (size << 14) | (flip << 12);
    o[2] = (512 + tile) | (bank << 12);
}

static void actor(struct Fighter *f, int cpu, int duel, int result)
{
    int x = f->pos.x >> 8, y = f->pos.y >> 8;
    int tile = (f->walk & 4) ? ((f->walk & 8) ? 8 : 4) : 0;
    int flash = !result && (f->hurt & 8);
    if (f->hp)
        obj(1+cpu, x-8, y-8, 0, 1, cpu*12+tile, flash ? 2 : cpu, f->left);
    if (duel && !result && (f->phase == WINDUP || f->phase == STRIKE))
        obj(13+cpu, x-32, y-32, 0, 3, f->phase == WINDUP ? 24 : 88, cpu, 0);
}

static void render(struct Duel *d, int mode)
{
    int i, y;
    struct Fighter *p = &d->player, *r = &d->rival;
    for (i = 0; i < 15; i++)
        OAM[4*i] = 512;
    if (!mode)
        return;
    actor(p, 0, mode == 2, d->result);
    if (mode == 1)
        return;
    actor(r, 1, 1, d->result);
    /* Shift each gauge away from nearby fighters. */
    for (i = 0; i < LIFE; i++) {
        y = ((p->pos.y < 22*256 && p->pos.x < 98*256) ||
             (r->pos.y < 22*256 && r->pos.x < 98*256)) ? 148 : 4;
        obj(3+i, 5+16*i, y, 1, 0, 152+2*(i < p->hp), 0, 0);
        y = ((p->pos.y < 22*256 && p->pos.x > 142*256) ||
             (r->pos.y < 22*256 && r->pos.x > 142*256)) ? 148 : 4;
        obj(8+i, 219-16*i, y, 1, 0, 152+2*(i < r->hp), 1, 0);
    }
    if (d->result)
        obj(0, 88, 64, 1, 3, 156+32*(d->result-1), 0, 0);
}

void demo(void)
{
    struct Duel duel;
    struct Fighter *p = &duel.player, *r = &duel.rival;
    int i, keys, pressed, last = 0, mode = 0, dx, dy;
    unsigned frames = 0;
    u16 start;
    DISPLAY = 128;
    for (i = 0; i < 128; i++)
        OAM[i * 4] = 512;
    upload(0x5000000, colors, 304);
    upload(0x6000000, title, 19200);
    upload(0x600a000, court, 19200);
    upload(0x6014000, hero, 252*16);
    DuelReset(&duel);
    REG(0x4000102) = 128;
    for (;;) {
        while (LINE >= 160) {}
        while (LINE < 160) {}
        start = TIMER;
        keys = ~KEYS & 1023;
        pressed = keys & ~last;
        last = keys;
        if (pressed & 2)
            mode = 0;
        else if ((!mode && (pressed & 521)) || (mode && (pressed & 4)) ||
                 (mode == 2 && duel.result && (pressed & 9))) {
            if (!mode)
                mode = (pressed & 512) ? 1 : 2;
            DuelReset(&duel);
            if (mode == 1)
                ArenaReset(&p->pos);
        } else if (mode) {
            dx = !!(keys & 16) - !!(keys & 32);
            dy = !!(keys & 128) - !!(keys & 64);
            if (mode == 2)
                DuelStep(&duel, dx, dy, pressed & 1);
            else {
                ArenaStep(&p->pos, dx, dy);
                if (dx)
                    p->left = dx < 0;
                p->walk = dx || dy ? (p->walk + 1) & 15 : 0;
            }
        }
        render(&duel, mode);
        DISPLAY = VIDEO | (mode ? 16 : 0);
        TRACE->pos.x = p->pos.x;
        TRACE->pos.y = p->pos.y;
        TRACE->playing = mode;
        TRACE->frames = ++frames;
        TRACE->rx = r->pos.x;
        TRACE->ry = r->pos.y;
        TRACE->hp = p->hp;
        TRACE->rivalHp = r->hp;
        TRACE->phase = p->phase;
        TRACE->rivalPhase = r->phase;
        TRACE->result = duel.result;
        TRACE->hurt = p->hurt;
        TRACE->rivalHurt = r->hurt;
        TRACE->cycles = (u16)(TIMER - start);
        TRACE->endLine = LINE;
    }
}
