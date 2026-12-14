// Disposable native overlay. Only sprite positions, tints and the text panel change.
#include "global.h"
#include "battle.h"
#include "battle_interface.h"
#include "constants/rgb.h"
#include "main.h"
#include "menu.h"
#include "move.h"
#include "string_util.h"
#include "util.h"
#include "window.h"
#include "practice.h"
#include <stdio.h>

static struct Practice training;
static void (*resumeTurn)(void);
static s16 home[2][4];

static struct Sprite *Actor(int i)
{
    return &gSprites[gBattlerSpriteIds[i]];
}

static struct Sprite *Box(int i)
{
    return &gSprites[gHealthboxSpriteIds[i]];
}

static void Pose(int i, struct Fighter *f)
{
    struct Sprite *s = Actor(i);
    // Project the full R2 court between the health boxes and message panel.
    int offset = f->phase == STRIKE ? 5 : f->phase == WINDUP ? -3 : 0;
    s->x = 24 + (f->pos.x >> 8) * 4 / 5 + (f->left ? -offset : offset);
    s->y = 43 + (f->pos.y >> 8) / 3 - (f->walk >> 3);
    BlendPalette(256 + 16 * s->oam.paletteNum, 16,
                 f->hurt ? 10 : f->phase == WINDUP ? 6 : 0,
                 f->hurt ? RGB_WHITE : RGB(31, 6, 0));
}

static void Panel(void)
{
    static const u8 label[] = _("P0   PRACTICE      PP ");
    static const u8 score[] = _("     HITS ");
    static const u8 help[] = _("Z  ATTACK      X  RETURN");
    static const u8 done[] = _("END      X  RETURN");
    static const u8 colors[] = {15, 1, 6};
    u8 text[64];
    u8 *p = StringCopy(text, label);
    p = ConvertIntToDecimalStringN(p, training.pp, STR_CONV_MODE_LEFT_ALIGN, 3);
    p = StringCopy(p, score);
    ConvertIntToDecimalStringN(p, training.hits, STR_CONV_MODE_LEFT_ALIGN, 1);
    FillWindowPixelBuffer(B_WIN_MSG, PIXEL_FILL(15));
    AddTextPrinterParameterized3(B_WIN_MSG, FONT_NORMAL, 0, 0, colors, TEXT_SKIP_DRAW, text);
    AddTextPrinterParameterized3(B_WIN_MSG, FONT_NORMAL, 0, 16, colors, TEXT_SKIP_DRAW,
                                 training.duel.result ? done : help);
    CopyWindowToVram(B_WIN_MSG, COPYWIN_GFX);
}

static void PracticeFrame(void)
{
    unsigned held = gMain.heldKeysRaw;
    int pp = training.pp, hits = training.hits, result = training.duel.result;
    if (gMain.newKeysRaw & B_BUTTON) {
        for (int i = 0; i < 2; i++) {
            Actor(i)->x = home[i][0];
            Actor(i)->y = home[i][1];
            Box(i)->x = home[i][2];
            Box(i)->y = home[i][3];
            BlendPalette(256 + 16 * Actor(i)->oam.paletteNum, 16, 0, RGB_WHITE);
        }
        FillWindowPixelBuffer(B_WIN_MSG, PIXEL_FILL(15));
        CopyWindowToVram(B_WIN_MSG, COPYWIN_GFX);
        gBattleMainFunc = resumeTurn;
        fprintf(stderr, "P0 exit frames=%d moves=%d hits=%d pp=%d hp=%d,%d actual=%d x=%d\n",
                training.frames, training.attempts, hits, pp, gBattleMons[0].hp,
                gBattleMons[1].hp, gBattleMons[0].pp[0], training.duel.player.pos.x);
        return;
    }
    PracticeStep(&training, !!(held & DPAD_RIGHT) - !!(held & DPAD_LEFT),
                 !!(held & DPAD_DOWN) - !!(held & DPAD_UP), gMain.newKeysRaw & A_BUTTON);
    Pose(0, &training.duel.player);
    Pose(1, &training.duel.rival);
    if (pp != training.pp || hits != training.hits || result != training.duel.result)
        Panel();
}

void P0TryPractice(void)
{
    enum Move move = gBattleMons[0].moves[0];
    if (!(gMain.heldKeysRaw & SELECT_BUTTON) || !(gBattleTypeFlags & BATTLE_TYPE_FIRST_BATTLE)
        || (gBattleTypeFlags & (BATTLE_TYPE_DOUBLE | BATTLE_TYPE_LINK | BATTLE_TYPE_TRAINER))
        || gBattlersCount != 2 || gAbsentBattlerFlags || !gBattleMons[0].pp[0]
        || (move != MOVE_POUND && move != MOVE_SCRATCH && move != MOVE_TACKLE))
        return;
    for (int i = 0; i < 2; i++)
        if (gBattlerSpriteIds[i] >= MAX_SPRITES || gHealthboxSpriteIds[i] >= MAX_SPRITES)
            return;
    for (int i = 0; i < 2; i++) {
        home[i][0] = Actor(i)->x;
        home[i][1] = Actor(i)->y;
        home[i][2] = Box(i)->x;
        home[i][3] = Box(i)->y;
        Box(i)->x = i ? 32 : 152;
        Box(i)->y = 16;
    }
    PracticeStart(&training, gBattleMons[0].pp[0]);
    fprintf(stderr, "P0 entry pp=%d hp=%d,%d move=%d type=%d power=%u\n", training.pp,
            gBattleMons[0].hp, gBattleMons[1].hp, move, GetMoveType(move), GetMovePower(move));
    resumeTurn = gBattleMainFunc;
    Panel();
    gBattleMainFunc = PracticeFrame;
}
