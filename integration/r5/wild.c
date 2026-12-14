#include "global.h"
#include "util.h"
#include "constants/rgb.h"
#include "battle.h"
#include "battle_main.h"
#include "battle_interface.h"
#include "battle_util.h"
#include "battle_script_commands.h"
#include "battle_message.h"
#include "constants/battle_script_commands.h"
#include "constants/maps.h"
#include "constants/moves.h"
#include "constants/species.h"
#include "constants/songs.h"
#include "data.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "sound.h"
#include "string_util.h"
#include "window.h"
#include "rt_combat.h"

// Kept after exit for read-only inspection by the Lab driver.
struct Wild {
    u32 active, frames, gaps, peakLines, spent[2], hits[2], lastBlank;
    struct Duel duel;
    void (*classic)(void);
    s16 x[2], y[2];
    u8 slot[2];
};
EWRAM_DATA struct Wild gRtWild = {0};
#define W gRtWild

static struct Pokemon *PartyMon(int i)
{
    return &(i ? gEnemyParty : gPlayerParty)[gBattlerPartyIndexes[i]];
}

static struct Sprite *Actor(int i)
{
    return &gSprites[gBattlerSpriteIds[i]];
}

static int ContactSlot(int i)
{
    int j;
    struct BattlePokemon *m = &gBattleMons[i];
    for (j = 0; j < MAX_MON_MOVES; j++) {
        int move = m->moves[j];
        if (m->pp[j] && (move == MOVE_POUND || move == MOVE_SCRATCH
            || move == MOVE_TACKLE || move == MOVE_PECK || move == MOVE_QUICK_ATTACK))
            return j;
    }
    return -1;
}

static const u8 sColors[] = {15, 1, 6};

static void ShowPP(void)
{
    u8 digits[4];
    ConvertIntToDecimalStringN(digits, gBattleMons[0].pp[W.slot[0]], STR_CONV_MODE_LEFT_ALIGN, 2);
    FillWindowPixelRect(B_WIN_MSG, PIXEL_FILL(15), 144, 0, 16, 16);
    AddTextPrinterParameterized3(B_WIN_MSG, FONT_NORMAL, 144, 0, sColors, TEXT_SKIP_DRAW, digits);
    CopyWindowRectToVram(B_WIN_MSG, COPYWIN_GFX, 18, 0, 2, 2);
}

static void ShowControls(void)
{
    static const u8 button[] = _("A  ");
    static const u8 pp[] = _("PP");
    static const u8 help[] = _("D-Pad  MOVE     B  CLASSIC");
    u8 msg[24];
    StringCopy(StringCopy(msg, button), gMoveNames[gBattleMons[0].moves[W.slot[0]]]);
    FillWindowPixelBuffer(B_WIN_MSG, PIXEL_FILL(15));
    AddTextPrinterParameterized3(B_WIN_MSG, FONT_NORMAL, 0, 0, sColors, TEXT_SKIP_DRAW, msg);
    AddTextPrinterParameterized3(B_WIN_MSG, FONT_NORMAL, 124, 0, sColors, TEXT_SKIP_DRAW, pp);
    AddTextPrinterParameterized3(B_WIN_MSG, FONT_NORMAL, 0, 16, sColors, TEXT_SKIP_DRAW, help);
    ShowPP();
    CopyWindowToVram(B_WIN_MSG, COPYWIN_GFX);
}

static void Spend(int i)
{
    int slot = W.slot[i];
    u8 *pp = &gBattleMons[i].pp[slot];
    (*pp)--;
    SetMonData(PartyMon(i), MON_DATA_PP1 + slot, pp);
    W.spent[i]++;
    if (!i)
        ShowPP();
}

static void Hit(int i)
{
    int target = i ^ 1;
    struct BattlePokemon *m = &gBattleMons[target];
    u16 move = gBattleMons[i].moves[W.slot[i]];
    gBattlerAttacker = i;
    gBattlerTarget = target;
    gCurrentMove = move;
    gCritMultiplier = 1;
    gBattleMoveDamage = CalculateBaseDamage(&gBattleMons[i], m, move, 0, 0, 0, i, target);
    if (TypeCalc(move, i, target) & MOVE_RESULT_NO_EFFECT)
        return;
    if (gBattleMoveDamage > m->hp)
        gBattleMoveDamage = m->hp;
    m->hp -= gBattleMoveDamage;
    SetMonData(PartyMon(target), MON_DATA_HP, &m->hp);
    UpdateHealthboxAttribute(gHealthboxSpriteIds[target], PartyMon(target), HEALTHBOX_HEALTH_BAR);
    if (!target)
        UpdateHealthboxAttribute(gHealthboxSpriteIds[0], PartyMon(0), HEALTHBOX_CURRENT_HP);
    W.hits[i]++;
    PlaySE(SE_M_HORN_ATTACK);
}

static void Pose(int i, struct Fighter *f)
{
    struct Sprite *s = Actor(i);
    int wind = f->phase == WINDUP;
    int strike = f->phase == STRIKE;
    int offset = strike ? 6 : wind ? -3 : 0;
    s->x = (f->pos.x >> 8) + (f->left ? -offset : offset);
    s->y = (f->pos.y >> 8) - (wind ? 3 : (f->walk >> 3));
    BlendPalette(256 + 16 * s->oam.paletteNum, 16,
                 f->hurt ? 10 : strike ? 8 : wind ? 6 : 0,
                 f->hurt || strike ? RGB_WHITE : RGB(31, 6, 0));
}

static void Leave(void)
{
    int i;
    // The native faint handler owns the animation, XP, level and outcome.
    static const u8 faint[] = {B_SCR_OP_TRYFAINTMON, BS_TARGET, 0, 0, 0, 0, 0, B_SCR_OP_END2};
    W.active = 0;
    for (i = 0; i < 2; i++) {
        struct Sprite *s = Actor(i);
        s->x = W.x[i];
        s->y = W.y[i];
        BlendPalette(256 + 16 * s->oam.paletteNum, 16, 0, RGB_WHITE);
        InitBattlerHealthboxCoords(i);
    }
    FillWindowPixelBuffer(B_WIN_MSG, PIXEL_FILL(15));
    CopyWindowToVram(B_WIN_MSG, COPYWIN_GFX);
    gBattleMainFunc = W.classic;
    if (!gBattleMons[0].hp || !gBattleMons[1].hp) {
        gCurrentTurnActionNumber = gBattlersCount - 1;
        gBattleMainFunc = BattleTurnPassed;
        BattleScriptExecute(faint);
    } else {
        gBattleMoveDamage = 0;
        gBattleMovePower = 0;
        gCurrentMove = MOVE_NONE;
    }
}

static void Constrain(struct Fighter *f)
{
    if (f->pos.x < 32*256) f->pos.x = 32*256;
    if (f->pos.x > 208*256) f->pos.x = 208*256;
    if (f->pos.y < 51*256) f->pos.y = 51*256;
    if (f->pos.y > 94*256) f->pos.y = 94*256;
}

static void Step(void)
{
    struct Fighter *a = &W.duel.player, *b = &W.duel.rival;
    int held = gMain.heldKeysRaw;
    int start = REG_VCOUNT;
    int lines;
    int oldPlayer = a->phase;
    int oldRival = b->phase;
    if ((gMain.newKeysRaw & B_BUTTON)
        || (a->phase == READY && !gBattleMons[0].pp[W.slot[0]])
        || ((b->phase == READY || b->phase == RECOVER) && !gBattleMons[1].pp[W.slot[1]])) {
        Leave();
        return;
    }
    if (W.frames && gMain.vblankCounter1 - W.lastBlank != 1)
        W.gaps++;
    W.lastBlank = gMain.vblankCounter1;
    W.frames++;
    // R2 resolves movement and contact once. Only Hit commits native HP.
    a->hp = gBattleMons[0].hp;
    b->hp = gBattleMons[1].hp;
    DuelStep(&W.duel, !!(held & DPAD_RIGHT) - !!(held & DPAD_LEFT),
             !!(held & DPAD_DOWN) - !!(held & DPAD_UP),
             (gMain.newKeysRaw & A_BUTTON) && gBattleMons[0].pp[W.slot[0]]);
    if (a->phase == WINDUP && oldPlayer != WINDUP) Spend(0);
    if (b->phase == WINDUP && oldRival != WINDUP) Spend(1);
    if (b->hp < gBattleMons[1].hp) Hit(0);
    // Player wins a simultaneous lethal contact. A fainted rival cannot hit back.
    if (a->hp < gBattleMons[0].hp && gBattleMons[1].hp) Hit(1);
    a->hp = gBattleMons[0].hp;
    b->hp = gBattleMons[1].hp;
    W.duel.result = LIVE;
    Constrain(a);
    Constrain(b);
    Pose(0, a);
    Pose(1, b);
    lines = REG_VCOUNT - start;
    if (lines < 0) lines += 228;
    if (lines > W.peakLines) W.peakLines = lines;
    if (!gBattleMons[0].hp || !gBattleMons[1].hp)
        Leave();
}

void RtWildTry(void)
{
    int i;
    int species = gBattleMons[0].species;
    if (gBattleTypeFlags != BATTLE_TYPE_IS_MASTER || gBattlersCount != 2 || gBattleWeather || gAbsentBattlerFlags
        || gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_ROUTE101)
        || gSaveBlock1Ptr->location.mapNum != MAP_NUM(MAP_ROUTE101))
        return;
    if (species != SPECIES_TREECKO && species != SPECIES_TORCHIC
        && species != SPECIES_MUDKIP && species != SPECIES_TAILLOW
        && species != SPECIES_ZIGZAGOON && species != SPECIES_POOCHYENA)
        return;
    species = gBattleMons[1].species;
    if (species != SPECIES_WURMPLE && species != SPECIES_POOCHYENA && species != SPECIES_ZIGZAGOON)
        return;
    for (i = 0; i < 2; i++) {
        if (ContactSlot(i) < 0 || gBattleMons[i].status1 || gBattleMons[i].status2
            || gBattleMons[i].item || !gBattleMons[i].hp || gBattlerSpriteIds[i] >= MAX_SPRITES
            || gHealthboxSpriteIds[i] >= MAX_SPRITES)
            return;
    }
    W.active = 1;
    W.frames = W.gaps = W.peakLines = 0;
    W.classic = gBattleMainFunc;
    DuelReset(&W.duel);
    for (i = 0; i < 2; i++) {
        struct Sprite *box = &gSprites[gHealthboxSpriteIds[i]];
        W.slot[i] = ContactSlot(i);
        W.spent[i] = W.hits[i] = 0;
        W.x[i] = Actor(i)->x;
        W.y[i] = Actor(i)->y;
        box->x = i ? 32 : 152;
        box->y = 16;
    }
    ShowControls();
    gBattleMainFunc = Step;
}
