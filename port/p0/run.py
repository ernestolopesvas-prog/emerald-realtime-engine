"""Run the native opening twice. Use a different private output directory per run."""
from pathlib import Path
import re
import subprocess
import sys
import time

game, work = [Path(x).resolve() for x in sys.argv[1:]]
binary = game / "build/native64/pokeemerald-native"
work.mkdir(parents=True, exist_ok=False)
subprocess.run(["bash", game / "tests/smoke/run.sh", binary, work / "classic"],
               check=True, cwd=game)
out = work / "practice"
subprocess.run([sys.executable, Path(__file__).with_name("replay.py"), game, out], check=True)
start = time.monotonic()
with (out / "log").open("w") as log:
    subprocess.run([binary, "--headless", "--silent", "--unthrottled",
                    "--rtc-fixed", "1700000000", "--replay", "practice.replay",
                    "--out", ".", "--save", "p0.sav", "--rtc-offset", "p0.rtc"],
                   cwd=out, check=True, timeout=180, stdout=log, stderr=subprocess.STDOUT)
print(f"practice wall time {time.monotonic()-start:.2f} s")
log = (out / "log").read_text()
entry = re.findall(r"P0 entry pp=(\d+) hp=(\d+,\d+)", log)
exit_data = re.findall(r"P0 exit frames=(\d+) moves=(\d+) hits=(\d+) pp=(\d+) hp=(\d+,\d+) actual=(\d+) x=(\d+)", log)
if len(entry) != 1 or len(exit_data) != 1:
    raise SystemExit("Expected exactly one entry and one return")
frames, moves, hits, pp, hp, actual, x = exit_data[0]
if not (int(frames) > 60 and int(x) != 72*256 and moves == hits == "1"
        and (actual, hp) == entry[0] and int(pp) + 1 == int(actual)):
    raise SystemExit(f"Unexpected practice result {entry} {exit_data}")
print("P0 practice OK", entry, exit_data)
for label in ("25_saved", "27_continued"):
    facts = dict(line.split("=", 1) for line in (out / (label + ".txt")).read_text().splitlines())
    if (facts["party0_name"], facts["save_counter"], facts["controls_locked"],
        facts["map_name"], facts["in_battle"]) != ("Treecko", "1", "0", "MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB", "0"):
        raise SystemExit("Save round trip failed at " + label)
