#include "global.h"
#include "main.h"
#include "gpu_regs.h"
#include "bg.h"
#include "overworld.h"
#include "scanline_effect.h"
#include "task.h"
#include "palette.h"
#include "sprite.h"
#include "rt_combat.h"

static const u16 sCourt[] = INCBIN_U16("rt/court.bin");
static const u16 sHero[] = INCBIN_U16("rt/hero.bin");
static const u16 sColors[] = INCBIN_U16("rt/colors.bin");
EWRAM_DATA struct Duel gRtDuel = {0};
EWRAM_DATA unsigned gRtFrames = 0;
static EWRAM_DATA u16 sObjects[15 * 4] = {0};

#include "rt_render.h"

static void RtBlank(void)
{
    DmaCopy16(3, sObjects, (void *)OAM, sizeof(sObjects));
}

static void RtPlay(void)
{
    int held = gMain.heldKeysRaw;
    int pressed = gMain.newKeysRaw;
    if (pressed & B_BUTTON) {
        SetVBlankCallback(NULL);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_FORCED_BLANK);
        CB2_ReturnToFieldWithOpenMenu();
        return;
    }
    if ((pressed & SELECT_BUTTON) || (gRtDuel.result && (pressed & A_BUTTON)))
        DuelReset(&gRtDuel);
    else
        DuelStep(&gRtDuel, !!(held & DPAD_RIGHT) - !!(held & DPAD_LEFT),
                 !!(held & DPAD_DOWN) - !!(held & DPAD_UP), pressed & A_BUTTON);
    render(&gRtDuel, 2);
    gRtFrames++;
}

void RtInit(void)
{
    int i;
    if (gMain.state == 0) {
        SetVBlankCallback(NULL);
        SetHBlankCallback(NULL);
        ScanlineEffect_Stop();
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_FORCED_BLANK);
        gMain.state++;
        return;
    }
    ResetBgsAndClearDma3BusyFlags(0);
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_MOSAIC, 0);
    SetGpuReg(REG_OFFSET_BG2CNT, 0);
    for (i = REG_OFFSET_BG2PA; i <= REG_OFFSET_BG2Y_H; i += 2)
        SetGpuReg(i, i == REG_OFFSET_BG2PA || i == REG_OFFSET_BG2PD ? 256 : 0);
    DmaCopy16(3, sCourt, (void *)VRAM, sizeof(sCourt));
    DmaCopy16(3, sHero, (void *)(VRAM + 0x14000), sizeof(sHero));
    DmaCopy16(3, sColors, (void *)PLTT, sizeof(sColors));
    for (i = 0; i < 128; i++)
        ((volatile u16 *)OAM)[4*i] = 512;
    DuelReset(&gRtDuel);
    gRtFrames = 0;
    render(&gRtDuel, 2);
    RtBlank();
    SetVBlankCallback(RtBlank);
    SetGpuReg(REG_OFFSET_DISPCNT, 0x1444);
    SetMainCallback2(RtPlay);
}
