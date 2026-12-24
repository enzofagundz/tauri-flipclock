import struct, sys

data = open(sys.argv[1], "rb").read()
count = struct.unpack(">H", data[4:6])[0]
tables = {}
for i in range(count):
    tag, _, off, length = struct.unpack(">4sIII", data[12 + 16 * i:28 + 16 * i])
    tables[tag.decode()] = off
u16 = lambda o: struct.unpack(">H", data[o:o + 2])[0]
i16 = lambda o: struct.unpack(">h", data[o:o + 2])[0]
u32 = lambda o: struct.unpack(">I", data[o:o + 4])[0]

cmap = tables["cmap"]
glyph_of = {}
for i in range(u16(cmap + 2)):
    sub = cmap + u32(cmap + 8 + 8 * i)
    if u16(sub) == 4:
        segs = u16(sub + 6) // 2
        for s in range(segs):
            end = u16(sub + 14 + 2 * s)
            start = u16(sub + 16 + 2 * segs + 2 * s)
            delta = u16(sub + 16 + 4 * segs + 2 * s)
            ro_at = sub + 16 + 6 * segs + 2 * s
            ro = u16(ro_at)
            for c in range(48, 58):
                if start <= c <= end:
                    g = (c + delta) & 0xFFFF if ro == 0 else u16(ro_at + ro + 2 * (c - start))
                    glyph_of[c - 48] = g
        break

long_loca = i16(tables["head"] + 50)
def glyph_offset(g):
    loca = tables["loca"]
    return u32(loca + 4 * g) if long_loca else 2 * u16(loca + 2 * g)

def contours(g):
    at = tables["glyf"] + glyph_offset(g)
    n = i16(at)
    assert n > 0, "composite glyph"
    ends = [u16(at + 10 + 2 * i) for i in range(n)]
    total = ends[-1] + 1
    p = at + 10 + 2 * n
    p += 2 + u16(p)
    flags = []
    while len(flags) < total:
        f = data[p]; p += 1
        flags.append(f)
        if f & 8:
            flags += [f] * data[p]; p += 1
    def axis(p, short, same):
        v, out = 0, []
        for f in flags:
            if f & short:
                v += data[p] if f & same else -data[p]; p += 1
            elif not f & same:
                v += i16(p); p += 2
            out.append(v)
        return out, p
    xs, p = axis(p, 2, 16)
    ys, p = axis(p, 4, 32)
    start = 0
    for e in ends:
        yield [(xs[i], ys[i], flags[i] & 1) for i in range(start, e + 1)]
        start = e + 1

def flatten(c, steps=6):
    full = []
    for i, (x, y, on) in enumerate(c):
        px, py, pon = c[i - 1]
        if not on and not pon:
            full.append(((x + px) / 2, (y + py) / 2, 1))
        full.append((x, y, on))
    while not full[0][2]:
        full = full[1:] + full[:1]
    out, i, n = [], 0, len(full)
    while i < n:
        a = full[i]
        out.append((a[0], a[1]))
        b = full[(i + 1) % n]
        if b[2]:
            i += 1
            continue
        d = full[(i + 2) % n]
        for s in range(1, steps):
            t = s / steps
            out.append(tuple((1 - t) ** 2 * a[k] + 2 * t * (1 - t) * b[k] + t * t * d[k] for k in (0, 1)))
        i += 2
    return out

upm = u16(tables["head"] + 18)
ascent, descent = i16(tables["hhea"] + 4), i16(tables["hhea"] + 6)
EM, W, H = 82.0, 96.0, 136.0
scale = EM / upm
baseline = H / 2 + (ascent + descent) / 2 * scale

print("namespace flip\n")
for digit in range(10):
    g = glyph_of[digit]
    advance = u16(tables["hmtx"] + 4 * min(g, u16(tables["hhea"] + 34) - 1))
    left = (W - advance * scale) / 2
    values = []
    for c in contours(g):
        pts = [(left + x * scale, baseline - y * scale) for x, y in flatten(c)]
        values.append(len(pts))
        for x, y in pts:
            values += [round(x, 2), round(y, 2)]
    body = ", ".join(f"{float(v):.2f}" for v in values)
    print(f"fn glyph_{digit}() -> Vec<f32> {{\n    [{body}]\n}}\n")
print("fn glyph(d: u64) -> Vec<f32> {\n    match d {")
for d in range(9):
    print(f"        {d} => glyph_{d}(),")
print("        _ => glyph_9(),\n    }\n}")
