#include "motion.h"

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
};
#define TRACE ((volatile struct Trace *)0x2000000)

static void upload(unsigned address, const u16 *src, int count)
{
    volatile u16 *out = (volatile u16 *)address;
    while (count--)
        *out++ = *src++;
}

void demo(void)
{
    struct ArenaPosition p;
    int i, keys, pressed, last = 0, active = 0, walk = 0, left = 0;
    int dx, dy, tile;
    unsigned frames = 0;
    u16 start;

    DISPLAY = 128;
    for (i = 0; i < 128; i++)
        OAM[i * 4] = 512;
    upload(0x5000000, colors, 272);
    upload(0x6000000, title, 19200);
    upload(0x600a000, court, 19200);
    upload(0x6014000, hero, 192);
    ArenaReset(&p);
    REG(0x4000102) = 128;
    for (;;) {
        while (LINE >= 160) {}
        while (LINE < 160) {}
        start = TIMER;
        keys = ~KEYS & 1023;
        pressed = keys & ~last;
        last = keys;
        if (pressed & 2)
            active = 0;
        else if ((!active && (pressed & 9)) || (active && (pressed & 4))) {
            active = 1;
            left = walk = 0;
            ArenaReset(&p);
        } else if (active) {
            dx = !!(keys & 16) - !!(keys & 32);
            dy = !!(keys & 128) - !!(keys & 64);
            ArenaStep(&p, dx, dy);
            if (dx)
                left = dx < 0;
            walk = dx || dy ? (walk + 1) & 15 : 0;
        }
        tile = (walk & 4) ? ((walk & 8) ? 8 : 4) : 0;
        OAM[0] = active ? (p.y >> 8) - 8 : 512;
        OAM[1] = ((p.x >> 8) - 8) | (left << 12) | 0x4000;
        OAM[2] = 512 + tile;
        DISPLAY = VIDEO | (active << 4);
        TRACE->pos.x = p.x;
        TRACE->pos.y = p.y;
        TRACE->playing = active;
        TRACE->frames = ++frames;
        TRACE->cycles = (u16)(TIMER - start);
        TRACE->endLine = LINE;
    }
}
