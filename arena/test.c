#include <mgba/flags.h>
#include <mgba/core/core.h>
#include <mgba/gba/core.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static struct mCore *core;
static color_t pixels[160][240];
static unsigned frames, peak, latest;
static int x, y;

static unsigned readWord(unsigned index)
{
    return core->busRead32(core, 0x02000000 + 4 * index);
}

static void capture(const char *name)
{
    FILE *f = fopen(name, "wb");
    assert(f && sizeof(color_t) == 4);
    fprintf(f, "P6\n240 160\n255\n");
    for (int i = 0; i < 160; ++i)
        for (int j = 0; j < 240; ++j)
            assert(fwrite(&pixels[i][j], 1, 3, f) == 3);
    assert(!fclose(f));
}

static void tick(unsigned keys, int active)
{
    unsigned before = core->frameCounter(core);
    core->setKeys(core, keys);
    core->runFrame(core);
    assert(core->frameCounter(core) == before + 1);
    ++frames;
    assert(readWord(2) == frames);
    assert(readWord(3) == (unsigned)active);
    unsigned cost = readWord(4), line = readWord(5);
    assert(line >= 160 && line < 228 && cost > 0);
    if (cost > peak) peak = cost;
    if (line > latest) latest = line;
    x = readWord(0);
    y = readWord(1);
    assert(x >= 8*256 && x <= 232*256 && y >= 8*256 && y <= 152*256);
}

static void resetPosition(void)
{
    tick(4, 1);
    assert(x == 120*256 && y == 80*256);
}

static void directions(void)
{
    const int masks[] = {16,32,64,128,80,96,144,160};
    const int horizontal[] = {1,-1,0,0,1,-1,1,-1};
    const int vertical[] = {0,0,-1,1,-1,-1,1,1};
    for (int i = 0; i < 8; ++i) {
        resetPosition();
        int step = i < 4 ? 256 : 181;
        for (int n = 1; n <= 300; ++n) {
            tick(masks[i], 1);
            int a = n*step, b = n*step;
            if (a > 112*256) a = 112*256;
            if (b > 72*256) b = 72*256;
            assert(x == 120*256 + horizontal[i]*a);
            assert(y == 80*256 + vertical[i]*b);
            if (i == 4 && n == 60) capture("diagonal.ppm");
        }
        int u = x, v = y;
        tick(0, 1);
        tick(240, 1);
        assert(x == u && y == v);
    }
    resetPosition();
    tick(16|32|64, 1);
    assert(x == 120*256 && y == 79*256);
}

static void replay(void)
{
    static int positions[3600][2];
    const unsigned path[] = {80,128,32,96,16,160,64,144};
    for (int run = 0; run < 3; run++) {
        resetPosition();
        for (int n = 0; n < 3600; n++) {
            tick(path[(n/45)%8], 1);
            if (run) {
                assert(positions[n][0] == x && positions[n][1] == y);
            } else {
                positions[n][0] = x;
                positions[n][1] = y;
            }
        }
    }
}

enum { RX=6, RY, HP, RIVAL_HP, PHASE, RIVAL_PHASE, RESULT, HURT, RIVAL_HURT };

static void fight(int keys)
{
    int oldHp = readWord(HP), oldRival = readWord(RIVAL_HP);
    tick(keys, 2);
    int rx = readWord(RX), ry = readWord(RY);
    assert(rx >= 8*256 && rx <= 232*256 && ry >= 8*256 && ry <= 152*256);
    assert(abs(x-rx) >= 16*256 || abs(y-ry) >= 16*256);
    assert(readWord(HP) <= 5 && readWord(RIVAL_HP) <= 5);
    if (!(keys & 4)) {
        if (oldHp > (int)readWord(HP))
            assert(readWord(RIVAL_PHASE) == 2 && readWord(HURT) == 12);
        if (oldRival > (int)readWord(RIVAL_HP))
            assert(readWord(PHASE) == 2 && readWord(RIVAL_HURT) == 12);
    }
}

static void combat(void)
{
    tick(2, 0);
    tick(8, 2);
    assert(readWord(HP) == 5 && readWord(RIVAL_HP) == 5);
    for (int i=0; i<120 && !readWord(RIVAL_PHASE); ++i)
        fight(0);
    assert(readWord(RIVAL_PHASE) == 1 && readWord(RX) == 96*256);
    fight(0);
    capture("aviso.ppm");
    for (int i=0; i<34; ++i)
        fight(32);
    assert(readWord(HP) == 5 && readWord(RIVAL_PHASE) == 3);
    fight(4);
    for (int i=0; i<1200 && !readWord(RESULT); ++i)
        fight(0);
    assert(readWord(RESULT) == 2 && !readWord(HP));
    fight(0);
    capture("derrota.ppm");
    tick(1, 2);
    assert(!readWord(RESULT) && readWord(HP) == 5 && readWord(RIVAL_HP) == 5);
    int hits = 0, old = 5, dodge = 0;
    for (int i=0; i<1500 && !readWord(RESULT); ++i) {
        int dx = ((int)readWord(RX)-x)/256, dy = ((int)readWord(RY)-y)/256;
        int keys = (dx>0 ? 16 : dx<0 ? 32 : 0) | (dy>0 ? 128 : dy<0 ? 64 : 0);
        int dist = dx*dx + dy*dy;
        if (!readWord(PHASE) && dist <= 22*22)
            keys = 1;
        else if (readWord(RIVAL_PHASE) == 1 && readWord(PHASE) == 3 && dist < 35*35) {
            keys = ((keys & 48) ? (keys ^ 48) : keys);
            if (keys & 192) keys ^= 192;
            dodge++;
        }
        fight(keys);
        if ((int)readWord(RIVAL_HP) < old) {
            old--;
            hits++;
        }
        if (readWord(RIVAL_HURT) == 11 && hits == 2)
            capture("golpe.ppm");
    }
    printf("hits=%d retreat=%d remaining=%u rival=%u result=%u\n",
           hits,dodge,readWord(HP),readWord(RIVAL_HP),readWord(RESULT));
    assert(hits == 5 && dodge && readWord(RESULT) == 1);
    fight(0);
    capture("vitoria.ppm");
    for (int i=0; i<20; ++i) {
        fight(4);
        assert(!readWord(RESULT) && readWord(HP)==5 && readWord(RIVAL_HP)==5);
        for (int j=0; j<180; ++j)
            fight(16);
    }
    tick(2, 0);
}

int main(int argc, char **argv)
{
    core = GBACoreCreate();
    assert(argc == 2 && core && core->init(core));
    mCoreInitConfig(core, NULL);
    core->setVideoBuffer(core, &pixels[0][0], 240);
    assert(mCoreLoadFile(core, argv[1]));
    core->reset(core);
    core->setKeys(core, 0);
    for (int i = 0; i < 15; i++) core->runFrame(core);
    frames = readWord(2);
    printf("warmup %u\n", frames);
    assert(frames && frames <= 15);
    tick(0, 0);
    capture("menu.ppm");
    for (int i = 0; i < 20; ++i) {
        tick(512, 1);
        assert(x == 120*256 && y == 80*256);
        tick(16, 1);
        assert(x == 121*256);
        tick(2, 0);
        tick(0, 0);
        assert(core->busRead16(core, 0x7000000) == 512);
    }
    tick(512, 1);
    tick(0, 1);
    tick(0, 1);
    capture("arena.ppm");
    directions();
    replay();
    combat();
    printf("OK frames=%u peak=%u latest=VCOUNT%u\n", frames, peak, latest);
    core->deinit(core);
}
