"""Optional protocol check with the external Lab runner and our R2 only."""
import hashlib
from pathlib import Path
import subprocess
import sys
import tempfile

runner, game = map(Path, sys.argv[1:])
expected = "6d4bf1627d27baa2a5b12fda633e552cf7931dbbcb662312a199f952f627ed47"
if hashlib.sha256(game.read_bytes()).hexdigest() != expected:
    raise SystemExit("Expected the pinned R2 demo")
with tempfile.TemporaryDirectory() as tmp:
    commands = """frame 20 0
frame 2 1
screenshot duel.png
state checkpoint
frame 50 16
read 2000000 60
loadstate checkpoint
frame 50 16
read 2000000 60
quit
"""
    result = subprocess.run([runner.resolve(), game.resolve()], cwd=tmp,
                            input=commands, text=True, capture_output=True,
                            timeout=30, check=True)
    lines = result.stdout.splitlines()
    if (len(lines) != 10 or lines[:6] != ["ready"] + ["ok"]*5
            or lines[7:9] != ["ok", "ok"] or lines[6] != lines[9]):
        raise SystemExit("Unexpected runner response or replay divergence")
    trace = bytes.fromhex(lines[6])
    if len(trace) != 60 or int.from_bytes(trace[12:16], "little") != 2:
        raise SystemExit("Missing duel trace")
    if not (Path(tmp)/"duel.png").read_bytes().startswith(b"\x89PNG\r\n\x1a\n"):
        raise SystemExit("Missing capture")
    print("Lab: R2 duel, screenshot and 50-frame restore/replay OK")
