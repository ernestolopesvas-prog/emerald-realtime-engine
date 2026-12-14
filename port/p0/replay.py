"""Extend the pinned port's own route locally, without storing its contents here."""
import argparse
from pathlib import Path
import shutil

p = argparse.ArgumentParser()
p.add_argument("game", type=Path)
p.add_argument("out", type=Path)
args = p.parse_args()
src = args.game / "tests/smoke"
args.out.mkdir(parents=True, exist_ok=False)
shutil.copy(src / "opening_start.replay", args.out)
opening = (src / "opening.replay").read_text()
anchor = "screenshot 19b_battle"
if opening.count(anchor) != 1:
    p.error("Unknown opening route")
exercise = """
hold SELECT
mash A until battle_main=PracticeFrame max 1600
release SELECT
wait 2
screenshot p0_entry
hold RIGHT for 43
press A
wait 10
screenshot p0_contact
wait 16
hold LEFT for 12
screenshot p0_retreat
press B
wait 75
expect in_battle=1
expect battle_main=HandleTurnActionSelectionState
screenshot p0_restored
"""
(args.out / "practice.replay").write_text(opening.replace(anchor, anchor + exercise))
