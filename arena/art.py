"""Original indexed pixel art. All geometry is rasterized at build time."""
import random
import struct
from pathlib import Path
from PIL import Image, ImageDraw

rng = random.Random(31)
pick = rng.choice
rand = rng.randrange
palette = """001222 10233e 184267 196080 17839a 2dacac 70dfc9 baffe0
154246 1c6254 288368 40a977 63c87c 97db7a d0ef93 fff7cf
76506a a97064 dc9968 f7c978 ffdf91 e24a55 ff8064 ffa387
291e40 59355b 995075 c07880 fffff0 4c3653 344b61 99aaa1""".split()
im = Image.new("P", (240, 160), 3)
d = ImageDraw.Draw(im)
box, oval, line = d.rectangle, d.ellipse, d.line


def diamond(x, y, r, color):
    d.polygon([(x-r, y), (x, y-r), (x+r, y), (x, y+r)], color)


def bloom(x, y):
    c = pick([15, 23, 20])
    line((x, y-2, x, y+2), c)
    line((x-2, y, x+2, y), c)
    d.point((x, y), 21)


# Lagoon, ripples and cut sandstone terrace
for _ in range(700):
    x, y = rand(240), rand(160)
    line((x, y, x+rand(2, 16), y), pick([2, 4, 4, 5, 6]))
for inset, bottom, col in [(2, 163, 6), (4, 160, 8), (5, 157, 16),
                           (5, 153, 17), (5, 150, 20), (7, 148, 18),
                           (10, 145, 9), (12, 143, 11)]:
    d.rounded_rectangle((inset, inset, 239-inset, bottom), 25, col)
for r, c in [(64, 12), (62, 11), (59, 12), (58, 11), (32, 12),
             (30, 11), (26, 12)]:
    oval((120-r, 80-r, 120+r, 80+r), c)
for x, y in [(60, 80), (180, 80), (120, 20), (120, 140)]:
    diamond(x, y, 7, 11)
    diamond(x, y, 5, 14)
    diamond(x, y, 3, 11)
for i in range(580):
    x, y = rand(17, 222), rand(20, 140)
    if im.getpixel((x, y)) == 11:
        line((x, y, x+rand(1, 4), y), pick([10, 12, 12]))
        if i % 5 == 0:
            d.point((x+1, y-1), 13)
for x, y in [(120, 80), (39, 80), (201, 80)]:
    for dx, dy in [(0, -9), (0, 9), (-9, 0), (9, 0)]:
        diamond(x+dx, y+dy, 6, 13)
        diamond(x+dx, y+dy, 4, 12)
# Canopy clusters, with shadow, midtones and sunlit tips
for sx in [-1, 1]:
    for sy in [-1, 1]:
        for i in range(30):
            a = rand(54)
            b = rand(max(1, 34-a))
            x, y = (a if sx < 0 else 239-a), (b if sy < 0 else 159-b)
            r = rand(5, 12)
            for off, color in [(4, 8), (2, 9), (0, 10), (-3, 11)]:
                oval((x-r, y-r+off, x+r, y+r+off), color)
            for _ in range(7):
                u, v = x+rand(-5, 6), y+rand(-7, 1)
                line((u, v, u+2, v-1), pick([12, 13, 14]), 2)
            if i % 3 == 0:
                bloom(x, y)
for x in [9, 230]:
    for y in [46, 114]:
        box((x-6, y-5, x+6, y+8), 8)
        box((x-5, y-6, x+5, y+5), 17)
        box((x-5, y-6, x+5, y+1), 20)
        diamond(x, y-6, 6, 16)
        diamond(x, y-7, 5, 5)
        diamond(x-1, y-9, 2, 7)
Path("court.bin").write_bytes(im.tobytes())

# Tiny courier with a coral hood, scarf and golden plume
rows = [
    ".........##.....",
    ".......##yg#....",
    ".....##yg##.....",
    "....##rrr###....",
    "...#rppprrrr#...",
    "..#rprrgggggr#..",
    "..#rrg######g#..",
    "..#rg##w###w##..",
    "..#rg##w###w##..",
    "...#rr######r#..",
    ".##yggyyyygg#...",
    "#yg##bccccb#s#..",
    ".##s#bbbbbb##...",
    "...##gg##gg#....",
    "....#ss##ss#....",
    "....####.####..."]
inks = ".#ygprwbcst"
indices = [0, 24, 15, 19, 23, 21, 28, 2, 6, 25, 8]
tiles = bytearray()
for step in range(3):
    frame = [list(row) for row in rows]
    if step:
        x = 4 if step == 1 else 9
        frame[14][x:x+4] = "####"
        frame[15][x:x+4] = "...."
    for ty in (0, 8):
        for tx in (0, 8):
            for row in frame[ty:ty+8]:
                for x in range(tx, tx+8, 2):
                    tiles.append(inks.index(row[x]) | inks.index(row[x+1]) << 4)

glyphs = dict(zip("ABCDEFGHIJKLMNOPQRSTUVWXYZ",
                  "25755 65656 34443 65556 74647 74644 34553 55755 72227 11152 55655 44447 57755 57775 75557 75744 75573 75655 74217 72222 55557 55552 55775 55255 55222 71247".split()))



def label(y, words, size, col, stretch=1):
    x = 120 - (len(words)*4-1)*size//2
    for ch in words:
        for j, bits in enumerate(glyphs.get(ch, "")):
            for k in range(3):
                if int(bits) & (4 >> k):
                    a, b = x+k*size, y+j*size*stretch
                    box((a, b, a+size-1, b+size*stretch-1), col)
        x += 4*size


for y, c in [(5, 8), (2, 17), (0, 20)]:
    d.rounded_rectangle((35, 26+y, 204, 131+y), 15, c)
d.rounded_rectangle((38, 29, 201, 128), 12, 1, outline=16)
label(37, "I L H A", 2, 6)
for x in (65, 175):
    diamond(x, 42, 4, 19)
    diamond(x, 42, 1, 15)
for y, color in [(57, 21), (53, 20)]:
    label(y, "LU E", 7, color)
    for j, row in enumerate(["10001", "11011", "10101", "10001", "10001"]):
        for k, bit in enumerate(row):
            if bit == "1":
                x, top = 123 + 5*k, y + 7*j
                box((x, top, x+4, top+6), color)
d.rounded_rectangle((68, 95, 171, 112), 8, 6)
label(99, "A  DUELO", 2, 1)
label(118, "L TREINO   SELECT RESET   B SAI", 1, 15)
Path("title.bin").write_bytes(im.tobytes())


def gba(hexcode):
    r, g, b = bytes.fromhex(hexcode)
    return struct.pack("<H", (r >> 3) | ((g >> 3) << 5) | ((b >> 3) << 10))


Path("colors.bin").write_bytes(b"".join(gba(c) for c in palette).ljust(512, b"\0")
                              + b"".join(gba(palette[i]) for i in indices).ljust(32, b"\0"))

# OBJ tile offsets are shared with the hardware adapter in demo.c.
def pack(sprite):
    w, h = sprite.size
    for ty in range(0, h, 8):
        for tx in range(0, w, 8):
            for y in range(ty, ty+8):
                for x in range(tx, tx+8, 2):
                    tiles.append(sprite.getpixel((x, y)) | sprite.getpixel((x+1, y)) << 4)


def canvas(w, h):
    global d, box
    sprite = Image.new("P", (w, h))
    d = ImageDraw.Draw(sprite)
    box = d.rectangle
    return sprite


for stride in [0, 1, -1]:
    fox = canvas(16, 16)
    for x, s in [(1, 1), (14, -1)]:
        d.polygon([(x, 0), (x+6*s, 5), (x+s, 7)], 4, 1)
        d.line((x+s, 3, x+2*s, 4), 2)
    d.rounded_rectangle((2, 3, 13, 12), 4, 5, 1)
    d.rectangle((3, 6, 12, 9), 1)
    for x in (5, 10):
        d.line((x, 7, x, 8), 2)
        y = 14 + (stride if x == 5 else -stride)
        d.rectangle((x-2, 12, x+1, y), 7, 1)
    d.polygon([(2, 9), (7, 11), (13, 9), (11, 13), (4, 13)], 8, 1)
    d.point((7, 12), 6)
    pack(fox)

for active in [False, True]:
    ring = canvas(64, 64)
    for i in range(0, 360, 30):
        d.arc((2, 2, 62, 62), i, i+ (30 if active else 19), 1, 3)
        d.arc((3, 3, 61, 61), i, i+ (30 if active else 19), 6 if active else 4, 2)
        if active:
            d.arc((7, 7, 57, 57), i, i+21, 2, 2)
    if not active:
        d.rectangle((30, 10, 34, 20), 1)
        d.rectangle((31, 11, 33, 17), 6)
        d.point((32, 19), 6)
    pack(ring)

for full in (False, True):
    heart = canvas(16, 8)
    d.rounded_rectangle((0, 0, 15, 7), 2, 1)
    if full:
        d.rectangle((1, 1, 14, 5), 5)
        d.line((2, 1, 13, 1), 4)
    pack(heart)

for word in ["VITORIA", "DERROTA", "EMPATE"]:
    panel = canvas(64, 32)
    d.rounded_rectangle((0, 0, 63, 31), 6, 1, 3)
    # label() is centered at x=120 on the full display.
    temp = canvas(240, 32)
    label(6, word, 2, 2)
    label(21, "A  REPETIR", 1, 6)
    text = temp.crop((88, 0, 152, 32))
    for y in range(32):
        for x in range(64):
            ink = text.getpixel((x, y))
            if ink:
                panel.putpixel((x, y), ink)
    pack(panel)

assert len(tiles) == 252*32
Path("hero.bin").write_bytes(tiles)
with Path("colors.bin").open("ab") as out:
    for bank in ([0, 24, 15, 6, 7, 4, 28, 2, 5, 25, 8], [28]*11):
        out.write(b"".join(gba(palette[i]) for i in bank).ljust(32, b"\0"))
