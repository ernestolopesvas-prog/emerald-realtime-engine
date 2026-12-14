"""Add the opt-in encounter after building the verified R4 overlay."""
from pathlib import Path
import argparse
import hashlib
import subprocess
import shutil

p = argparse.ArgumentParser()
p.add_argument("game", type=Path)
game = p.parse_args().game
src = game / "src/battle_main.c"
module = game / "src/rt_wild.c"
digest = hashlib.sha256((game / "pokeemerald.gba").read_bytes()).hexdigest()
if digest != "ca2e66df1bcc2986fec719e2e4c99ceb9ca56903cf1e6a5958d12458aded6423":
    p.error("Build the R4 overlay first")
blob = subprocess.check_output(["git", "hash-object", src], text=True).strip()
if module.exists() or blob != "11fc168603f80a099134bc30e363dcc4c143d696":
    p.error("Unexpected source tree")
anchor = "    ResetSentPokesToOpponentValue();"
code = src.read_text()
if code.count(anchor) != 1:
    p.error("Unexpected encounter initialization")
hook = """
    if (gMain.heldKeysRaw & SELECT_BUTTON)
    {
        extern void RtWildTry(void);
        RtWildTry();
    }"""
shutil.copyfile(Path(__file__).with_name("wild.c"), module)
src.write_text(code.replace(anchor, anchor + hook))
