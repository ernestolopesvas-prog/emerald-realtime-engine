"""Private end-to-end checks for a clean build and a build with the R4 overlay.
Only controller inputs and in-game saves are used to reach the tested scenes.
"""
import argparse
from contextlib import contextmanager
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

parser = argparse.ArgumentParser()
parser.add_argument("reference", type=Path)
parser.add_argument("base", type=Path, help="clean .gba with adjacent .elf")
parser.add_argument("experiment", type=Path, help="R4 .gba with adjacent .elf")
parser.add_argument("runner", type=Path)
parser.add_argument("--captures", type=Path)
parser.add_argument("--r5", action="store_true", help="also exercise the opt-in Route 101 encounter")
args = parser.parse_args()
if not __debug__:
    sys.exit("Run without -O")
subprocess.run([sys.executable, Path(__file__).resolve().parents[1] / "private_base.py",
                args.reference, "--build", args.base], check=True)
if args.captures:
    args.captures.mkdir(mode=0o700, parents=True, exist_ok=False)


class Game:
    def __init__(self, path, work):
        listing = subprocess.check_output(["arm-none-eabi-nm", path.with_suffix(".elf")], text=True)
        self.symbols = {v[2]: int(v[0], 16) for line in listing.splitlines()
                        if len(v := line.split()) == 3}
        self.work = work
        shutil.copyfile(path, work / "game.gba")
        self.p = subprocess.Popen([args.runner.resolve(), "game.gba"], cwd=work,
                                  stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True)
        assert self.p.stdout.readline().strip() == "ready"

    def cmd(self, line):
        print(line, file=self.p.stdin, flush=True)
        reply = self.p.stdout.readline().strip()
        assert reply and reply != "failed", line
        return reply

    def snap(self, name):
        if args.captures:
            self.cmd("screenshot screen.png")
            shutil.copyfile(self.work / "screen.png", args.captures / (name + ".png"))

    def read(self, symbol, n=4, offset=0):
        addr = symbol if isinstance(symbol, int) else self.symbols[symbol]
        data = bytes.fromhex(self.cmd(f"read {addr+offset:x} {n}"))
        assert len(data) == n
        return data

    def word(self, symbol, offset=0):
        return int.from_bytes(self.read(symbol, 4, offset), "little")

    def callback(self, name):
        actual = self.word("gMain", 4) & ~1
        assert actual == self.symbols[name], (name, hex(actual))

    def free(self):
        self.callback("CB2_Overworld")
        assert self.read("sLockFieldControls", 1) == b"\0"

    def position(self):
        actor = self.read("gPlayerAvatar", 1, 5)[0]
        return self.read("gObjectEvents", 4, 36*actor+16)

    def frames(self, n, buttons=0):
        assert self.cmd(f"frame {n} {buttons}") == "ok"

    def play(self, sequence):
        # GBA key mask:duration. A bare duration releases all buttons.
        # count*mask:duration inserts 12 idle frames between presses.
        for token in sequence.split():
            count, repeat, key = token.partition("*")
            for _ in range(int(count) if repeat else 1):
                mask, _, frames = (key if repeat else token).rpartition(":")
                self.frames(int(frames), int(mask or 0))
                if repeat:
                    self.frames(12)

    def boot(self, save=None):
        if save:
            shutil.copyfile(save, self.work / "copy.sav")
            self.cmd("loadsave copy.sav")
        self.play("400 8:4 110 8:3 145")
        if not save:
            self.snap("title")
        self.play("8:4 160")

    def save(self, path):
        self.cmd("save dump.sav")
        data = (self.work / "dump.sav").read_bytes()
        assert len(data) == 131072
        path.write_bytes(data)
        return data


@contextmanager
def game(path):
    with tempfile.TemporaryDirectory() as work:
        g = Game(path, Path(work))
        try:
            yield g
        finally:
            g.p.communicate("quit\n", timeout=10)
            assert g.p.returncode == 0


def check_arena(g, cycles):
    g.free()
    pos = g.position()
    party = g.read("gPlayerParty", 600)
    location = g.read(g.word("gSaveBlock1Ptr"), 12)
    flash = g.save(g.work / "before")
    g.play("8:4 54")
    for i in range(cycles):
        g.play("772:3 68")
        g.callback("RtPlay")
        start = g.word("gRtFrames")
        x, y = g.word("gRtDuel"), g.word("gRtDuel", 4)
        assert (x, y) == (72*256, 80*256)
        if not i:
            g.snap("entry")
        g.play("80:29")
        assert g.word("gRtFrames") == start + 29
        assert (g.word("gRtDuel"), g.word("gRtDuel", 4)) == (x+29*181, y-29*181)
        if not i:
            g.snap("moving")
        g.play("1:3 12")
        assert g.word("gRtDuel", 12) in (2, 3)
        if not i:
            g.snap("strike")
        g.play("2:3 120")
        g.callback("CB2_Overworld")
        assert g.read("gPlayerParty", 600) == party
        assert g.read(g.word("gSaveBlock1Ptr"), 12) == location
        assert g.position() == pos
    g.snap("returned")
    g.play("2:4 30")
    g.free()
    assert flash == g.save(g.work / "after")
    print("OK arena cycles, position, party, flash", cycles, flush=True)


def journey(g):
    # Walk from the truck through the house, clock, rival and Route 101.
    g.play("16:18 16:90 100 28*1:10 100*1:15")
    g.free()
    g.snap("exploration")
    g.play("16:60 64:130 50 32:26 28 64:20 120 32:26 25 64:6 12 20*1:10")
    g.play("64:3 14 25*1:12 52*1:15 16:27 25 64:18 160 45*1:12")
    g.play("16:58 23 128:80 110 16:139 20 64:18 100 55*1:13")
    g.play("12*2:16 64:110 120 16:57 20 128:16 20 1:6 12 70*2:13")
    g.play("32:58 20 64:29 150 128:110 115 32:75 20 64:185 100 22*2:13")
    g.play("16:28 18 64:130 26*2:11 64:65 32*2:11 32:59 20 64:7 10 7*1:9 70 250")
    g.callback("BattleMainCB2")
    assert g.word("gBattleTypeFlags") & 16
    g.snap("first")
    g.play("92*1:11")
    assert g.read("gBattleOutcome", 1) == b"\1"
    g.play("52*2:11 1:8 30 46*2:13 1:8 22*2:14 128:130 140")
    g.free()
    assert g.read("gPlayerPartyCount", 1) == b"\1"
    g.play("8:3 40 3*128:3 1:3 95 12*1:8 500")
    g.free()
    print("OK story battle, overworld and save", flush=True)


with tempfile.TemporaryDirectory() as folder:
    old, new = Path(folder)/"old.sav", Path(folder)/"new.sav"
    with game(args.base) as g:
        g.boot()
        g.play("1:3 180 120*1:3 80*1:15 200 300 8:3 50 600 200 8:4 45")
        g.play("2*128:3 1:3 90 5*1:6 230 400")
        g.free()
        g.save(old)
        print("OK original boot, new game and save", flush=True)
    with game(args.experiment) as g:
        g.boot(old)
        g.play("1:4 180")
        check_arena(g, 1)
        journey(g)
        assert g.save(new) != old.read_bytes()
        pos = g.position()
        party = g.read("gPlayerParty", 600)
    with game(args.base) as g:
        g.boot(new)
        g.play("1:4 195")
        g.free()
        assert g.position() == pos and g.read("gPlayerParty", 600) == party
        print("OK original reads R4 save", flush=True)
    with game(args.experiment) as g:
        g.boot(new)
        g.play("1:4 190")
        check_arena(g, 20)
        g.play("16:55 20 64:272 80 16:12 16 64:255 30 32:92 20 64:105 30")
        g.play("16:121 30 128:36 20 32:53 170")
        for _ in range(40):
            if g.word("gMain", 4) & ~1 == g.symbols["BattleMainCB2"]:
                break
            g.play("16:100 22 32:78 23")
        g.callback("BattleMainCB2")
        assert not (g.word("gBattleTypeFlags") & 24)
        g.snap("wild")
        g.play("114*1:11")
        g.free()
        assert g.read("gBattleOutcome", 1) == b"\1"
        print("OK wild battle and return")

    # Fresh boot of the same save for a fixed path to the first rival.
    # Keep timing separate from the repeated menu and arena measurements.
    with game(args.experiment) as g:
        g.boot(new)
        g.play("1:4 190 16:55 20 64:272 80 16:12 16 64:255 30")
        g.play("32:92 20 64:105 30 16:121 30 128:36 20 32:53 170")
        g.play("16:100 22 32:78 23 16:96 220 114*1:11 32:39 25 64:82 20")
        g.play("128:45 22 16:98 21 64:144 100 112*1:12 16:60 22 64:230 40")
        g.play("32:12 21 64:217 100 104*1:12 32:85 20 64:180 50")
        g.play("128:57 20 32:60 23 64:34 112 60 64:116 20 38*1:10 15*2:8")
        g.play("128:90 128 16:61 25 64:274 30 64:220 60 16:93 21 64:145 42")
        g.play("32:75 22 64:34 18 1:8 40 32:74 20 64:46 20 16:59 25 1:8 32")
        g.play("32*1:10 184")
        g.callback("BattleMainCB2")
        assert g.word("gBattleTypeFlags") & 8
        g.snap("trainer")
        g.play("160*1:11")
        g.free()
        assert g.read("gBattleOutcome", 1) == b"\1"
        g.snap("route103")
        print("OK trainer battle and return")

    if args.r5:
        sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "r5"))
        from encounter import check_wild
        check_wild(game, args, new)
