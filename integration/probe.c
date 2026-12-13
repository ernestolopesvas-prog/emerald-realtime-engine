#include "bridge.h"
#include "gba/types.h"
#include "gba/io_reg.h"
#include "main.h"

/* Stand-ins for the two imported symbols. No game implementation is linked. */
struct Main gMain;
bool8 gLinkTransferringData;
static struct Duel state;
static int enabled;
static enum RtEvent event;
#define REPORT (*(volatile unsigned *)0x02000000)
#define CHECK(expr, id) do { if (!(expr)) return id; } while (0)

static void diagnostic(void)
{
    event = RtTick(&state, enabled);
}

static int run(void)
{
    int i;
    DuelReset(&state);
    gMain.callback2 = diagnostic;
    gMain.state = 73;
    gMain.heldKeys = DPAD_RIGHT | DPAD_UP;
    gMain.newKeys = 0;
    gMain.inBattle = 0;
    gLinkTransferringData = 0;
    enabled = 0;
    gMain.callback2();
    CHECK(event == RT_OFF && !state.clock, 1);
    enabled = 1;
    gMain.inBattle = 1;
    gMain.callback2();
    CHECK(event == RT_OFF && !state.clock, 2);
    gMain.inBattle = 0;
    gLinkTransferringData = 1;
    gMain.callback2();
    CHECK(event == RT_OFF && !state.clock, 3);
    gLinkTransferringData = 0;
    gMain.callback2();
    CHECK(event == RT_STEP && state.player.pos.x == 72*256+181 &&
          state.player.pos.y == 80*256-181, 4);
    gMain.heldKeys = A_BUTTON;
    gMain.newKeys = A_BUTTON;
    gMain.callback2();
    CHECK(state.player.phase == WINDUP, 5);
    gMain.newKeys = 0;
    for (i = 0; i < 40; i++)
        gMain.callback2();
    CHECK(state.player.phase == READY, 6);
    gMain.newKeys = B_BUTTON;
    gMain.callback2();
    CHECK(event == RT_EXIT && state.clock == 42, 7);
    DuelReset(&state);
    gMain.newKeys = gMain.heldKeys = 0;
    for (i = 0; i < 1200 && !state.result; i++)
        gMain.callback2();
    CHECK(event == RT_RESULT && state.result == LOSS, 8);
    CHECK(gMain.callback2 == diagnostic && gMain.state == 73, 9);
    return 0x3300;
}

void probe(void)
{
    REPORT = run();
    for (;;) {}
}
