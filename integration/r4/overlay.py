"""Install only into a disposable, already validated build of 6794a61."""
from pathlib import Path
import argparse
import subprocess
import sys

here = Path(__file__).resolve().parent
arena = here.parents[1] / "arena"
parser = argparse.ArgumentParser()
parser.add_argument("reference", type=Path)
parser.add_argument("game", type=Path)
args = parser.parse_args()
game = args.game.resolve()
subprocess.run([sys.executable, here.parent / "private_base.py", args.reference,
                "--build", game / "pokeemerald.gba"], check=True)

target = game / "src/start_menu.c"
blob = subprocess.check_output(["git", "hash-object", target], text=True).strip()
if blob != "647fc0378e82b078341faf9fddad966ea05d80b2":
    sys.exit("Expected an unmodified start_menu.c from 6794a61")
anchor = "static bool8 HandleStartMenuInput(void)\n{"
source = target.read_text()
if source.count(anchor) != 1:
    sys.exit("Unexpected menu structure")
hook = """
    if ((gMain.heldKeysRaw & (L_BUTTON | R_BUTTON)) == (L_BUTTON | R_BUTTON)
        && (gMain.newKeysRaw & SELECT_BUTTON) && !gPaletteFade.active
        && !gMain.inBattle && !gLinkTransferringData && !IsOverworldLinkActive()
        && !InUnionRoom() && !GetSafariZoneFlag() && !InBattlePike()
        && CurrentBattlePyramidLocation() == PYRAMID_LOCATION_NONE
        && !InMultiPartnerRoom())
    {
        gMenuCallback = RtLeaveMenu;
        FadeScreen(FADE_TO_BLACK, 0);
        return FALSE;
    }
"""
transition = """
extern void RtInit(void);

static bool8 RtLeaveMenu(void)
{
    if (gPaletteFade.active)
        return FALSE;
    PlayRainStoppingSoundEffect();
    RemoveExtraStartMenuWindows();
    CleanupOverworldWindowsAndTilemaps();
    SetMainCallback2(RtInit);
    return TRUE;
}

"""
renderer = (arena / "demo.c").read_text()
renderer = renderer[renderer.index("static void obj("):renderer.index("void demo(")]
files = {
    "include/rt_render.h": renderer.replace("OAM", "sObjects"),
    "src/rt_scene.c": (here / "scene.c").read_text(),
}
for name in ("motion", "combat"):
    for suffix, folder in (("c", "src"), ("h", "include")):
        code = (arena / f"{name}.{suffix}").read_text()
        for header in ("motion", "combat"):
            code = code.replace(f'"{header}.h"', f'"rt_{header}.h"')
        files[f"{folder}/rt_{name}.{suffix}"] = code
if any((game / path).exists() for path in files):
    sys.exit("Refusing to overwrite existing modules")
(game / "rt").mkdir()
subprocess.run([sys.executable, arena / "art.py"], cwd=game / "rt", check=True)
for path, text in files.items():
    (game / path).write_text(text)
target.write_text(source.replace(anchor, transition + anchor + hook))
