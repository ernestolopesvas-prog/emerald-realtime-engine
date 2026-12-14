"""Read-only Lab probes and button sequences for the R4 playthrough's Torchic."""
from itertools import permutations
import struct


def party(g):
    # Verify the real party record, including its checksum, after the battle.
    raw = g.read("gPlayerParty", 100)
    pid, trainer = struct.unpack_from("<II", raw)
    data = b"".join(struct.pack("<I", w ^ pid ^ trainer)
                    for w in struct.unpack_from("<12I", raw, 32))
    assert sum(struct.unpack("<24H", data)) % 65536 == int.from_bytes(raw[28:30], "little")
    order = list(permutations(range(4)))[pid % 24]
    growth = 12 * order.index(0)
    moves = 12 * order.index(1)
    assert struct.unpack_from("<H", data, growth)[0] == 280  # Torchic
    assert struct.unpack_from("<H", data, moves)[0] == 10   # Scratch
    return (int.from_bytes(raw[86:88], "little"), data[moves + 8],
            struct.unpack_from("<I", data, growth + 4)[0])


def read_scene(g):
    return struct.unpack("<8I", g.read("gRtWild", 32))


def enter(g, save):
    g.boot(save)
    g.play("1:4 190 16:55 20 64:272 80 16:12 16 64:255 30 32:92 20 64:105 30")
    g.play("16:121 30 128:36 20 32:53 170 16:100 22 32:78 23")
    g.callback("BattleMainCB2")
    assert g.word("gBattleTypeFlags") == 4
    for _ in range(45):
        g.play("6:10 4:10")
        if g.word("gRtWild"):
            break
    g.frames(4)
    assert g.word("gRtWild") and party(g) == (19, 35, 152)
    assert g.word("gBattleMons", 88) & 65535 == 286  # Poochyena
    assert g.read("gBattleMons", 3, 128) == bytes([15, 0, 3])


def win(g):
    g.snap("r5-entry")
    for _ in range(350):
        active, frames, gaps, peak, spent, used, hits, counters = read_scene(g)
        assert hits <= spent and counters <= used
        assert party(g) == (19 - 4*counters, 35 - spent, 152)
        assert g.read("gBattleMons", 1, 124)[0] == 35 - used
        assert g.read("gBattleMons", 1, 128)[0] == max(0, 15 - 6*hits)
        if not active:
            break
        x, y, _, phase = struct.unpack("<4i", g.read("gRtWild", 16, 36))
        u, v = struct.unpack("<2i", g.read("gRtWild", 8, 72))
        dx, dy = (u-x)//256, (v-y)//256
        keys = (16 if dx > 3 else 32 if dx < -3 else 0)
        keys |= (128 if dy > 3 else 64 if dy < -3 else 0)
        if phase == 0 and dx*dx + dy*dy < 25**2:
            keys |= 1
        if hits == 1 and phase == 2:
            g.snap("r5-hit")
        g.frames(3, keys)
    assert not active and gaps == 0 and (spent, hits, counters) == (3, 3, 1)
    print("OK win, frames/gaps/peak lines", frames, gaps, peak, flush=True)
    g.play("12*1:10")
    g.snap("r5-exp")
    g.play("20*1:10")
    g.free()
    g.snap("r5-return")
    assert g.read("gBattleOutcome", 1) == b"\1"
    # Single participant, no trade or items. Native yield 55 at level 3.
    assert party(g) == (15, 32, 152 + 55*3//7)
    g.frames(180)
    assert party(g) == (15, 32, 175) and read_scene(g)[4:] == (spent, used, hits, counters)
    print("OK HP 15, PP 32, EXP 152 -> 175 once", flush=True)


def check_wild(game, args, save):
    with game(args.experiment) as g:
        enter(g, save)
        win(g)
        g.play("8:3 40 3*128:3 1:3 95 12*1:8 500")
        g.free()
        final = save.with_name("r5.sav")
        assert g.save(final) != save.read_bytes()
    with game(args.base) as g:
        g.boot(final)
        g.play("1:4 195")
        g.free()
        assert party(g) == (15, 32, 175)
        print("OK original reads R5 result", flush=True)

    with game(args.experiment) as g:
        enter(g, save)
        g.frames(131)
        g.play("1:20")
        assert read_scene(g)[4:] == (1, 1, 0, 1)  # held A, missed once
        g.play("2:3 90")
        assert not g.word("gRtWild") and party(g) == (15, 34, 152)
        g.snap("r5-classic")
        g.play("100*1:11")
        g.free()
        assert party(g)[2] == 175
        print("OK miss, B, classic win", flush=True)

    with game(args.experiment) as g:
        enter(g, save)
        g.play("96:50 32:10")
        for i in range(22):
            for _ in range(70):
                if g.word("gRtWild", 84) == 1:
                    break
                g.frames(3)
            g.frames(46, 64 if i % 2 else 128)
            g.frames(180, 32 if i % 2 else 16)
            if g.word("gRtWild", 4) > 3600:
                break
        active, frames, gaps, peak, spent, used, hits, counters = read_scene(g)
        assert active and frames >= 3600 and gaps == spent == hits == counters == 0
        assert used >= 15 and party(g) == (19, 35, 152)
        print("OK dodge, frames/gaps/peak lines/attempts", frames, gaps, peak, used, flush=True)

    with game(args.experiment) as g:
        enter(g, save)
        g.play("360 360")
        assert not g.word("gRtWild") and read_scene(g)[7] == 5
        g.play("30*1:10")
        assert g.read("gBattleOutcome", 1) == b"\2"
        assert party(g)[2] == 152
        print("OK loss, no XP", flush=True)
