#include <mgba/flags.h>
#include <mgba/core/core.h>
#include <mgba/gba/core.h>
#include <assert.h>
#include <stdio.h>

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
        tick(i&1 ? 8 : 1, 1);
        assert(x == 120*256 && y == 80*256);
        tick(16, 1);
        assert(x == 121*256);
        tick(2, 0);
        tick(0, 0);
        assert(core->busRead16(core, 0x7000000) == 512);
    }
    tick(1, 1);
    tick(0, 1);
    tick(0, 1);
    capture("arena.ppm");
    directions();
    replay();
    printf("OK frames=%u peak=%u latest=VCOUNT%u\n", frames, peak, latest);
    core->deinit(core);
}
