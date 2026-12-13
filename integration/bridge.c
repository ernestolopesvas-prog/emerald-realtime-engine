#include "bridge.h"

#ifdef RT_EMERALD_PROBE
#include "gba/types.h"
#include "gba/io_reg.h"
#include "main.h"
#endif

enum RtEvent RtTick(struct Duel *duel, int enabled)
{
#ifdef RT_EMERALD_PROBE
    int held, pressed;
    if (!enabled || !duel || gMain.inBattle || gLinkTransferringData)
        return RT_OFF;
    held = gMain.heldKeys;
    pressed = gMain.newKeys;
    if (pressed & B_BUTTON)
        return RT_EXIT;
    if (!duel->result)
        DuelStep(duel, !!(held & DPAD_RIGHT) - !!(held & DPAD_LEFT),
                 !!(held & DPAD_DOWN) - !!(held & DPAD_UP), pressed & A_BUTTON);
    return duel->result ? RT_RESULT : RT_STEP;
#else
    (void)duel;
    (void)enabled;
    return RT_OFF;
#endif
}
