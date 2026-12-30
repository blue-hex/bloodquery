#!/usr/bin/env python3
"""Writes icons.blood from Lucide outlines, so the app needs no image files for its icons.

    python3 scripts/icons.py path/to/node_modules/lucide > icons.blood

Only needed when an icon is added. Lucide is ISC licensed; see notices/lucide.txt.
"""
import json, math, os, re, sys

# Name in the app, name in Lucide.
ICONS = dict(pair.split("=") for pair in """
table=table-2 view=eye columns=columns-3 panel-left=panel-left panel-right=panel-right query=square-terminal
plus=plus minus=minus close=x search=search down=chevron-down up=chevron-up right=chevron-right left=chevron-left
moon=moon sun=sun filter=list-filter export=download key=key-round link=arrow-up-right folder=folder check=check
lock=lock chart=chart-column pin=pin refresh=rotate-cw more=ellipsis clock=clock history=rotate-ccw-clock
warning=triangle-exclamation-point database=database production=globe staging=flask-conical local=laptop
expand=maximize-2 shrink=minimize-2 diagram=workflow saved=bookmark
""".split())


def num(x):
    text = f"{x:.3f}".rstrip("0").rstrip(".")
    return "0.0" if text in ("", "-0") else text if "." in text else text + ".0"


def arc(cx, cy, r, a, b):
    if b < a:
        a, b = b, a
    return f"c.arc(at(k,{num(cx)},{num(cy)}),{num(r)}*k,{num(a)},{num(b)},st)"


def line(x0, y0, x1, y1):
    # A dot is a very short stroke with round ends.
    return f"seg(mut c,k,st,{num(x0)},{num(y0)},{num(x1)},{num(y1)})"


def cubic(*p):
    points = ",".join(f"at(k,{num(p[i])},{num(p[i + 1])})" for i in range(0, 8, 2))
    return f"c.cubic_bezier({points},st)"


def svg_arc(x0, y0, rx, ry, turn, large, sweep, x1, y1):
    if (x0, y0) == (x1, y1):
        return []
    # An oval is a circle in squashed coordinates.
    squash = ry / rx
    assert squash == 1 or turn == 0, "tilted ovals are not needed"
    y0, y1 = y0 / squash, y1 / squash
    dx, dy = (x0 - x1) / 2, (y0 - y1) / 2
    half = math.hypot(dx, dy)
    r = max(rx, half)
    f = math.sqrt(max(0.0, r * r / (half * half) - 1)) * (-1 if bool(large) == bool(sweep) else 1)
    cx, cy = f * dy + (x0 + x1) / 2, -f * dx + (y0 + y1) / 2
    a, b = math.atan2(y0 - cy, x0 - cx), math.atan2(y1 - cy, x1 - cx)
    if sweep and b < a:
        b += 2 * math.pi
    if not sweep and b > a:
        b -= 2 * math.pi
    if squash == 1:
        return [arc(cx, cy, r, a, b)]
    out, parts = [], max(1, math.ceil(abs(b - a) / (math.pi / 2) - 1e-6))
    step = (b - a) / parts
    q = 4 / 3 * math.tan(step / 4) * r
    for i in range(parts):
        u, w = a + i * step, a + (i + 1) * step
        p = [(cx + r * math.cos(u), cy + r * math.sin(u)), (cx + r * math.cos(u) - q * math.sin(u), cy + r * math.sin(u) + q * math.cos(u)),
             (cx + r * math.cos(w) + q * math.sin(w), cy + r * math.sin(w) - q * math.cos(w)), (cx + r * math.cos(w), cy + r * math.sin(w))]
        out.append(cubic(*(n for x, y in p for n in (x, y * squash))))
    return out


COUNT = dict(M=2, L=2, H=1, V=1, C=6, S=4, Q=4, A=7, Z=0)


def path(d):
    out, x, y, sx, sy, cmd, back = [], 0.0, 0.0, 0.0, 0.0, "", None
    at = 0

    def take(flag=False):
        nonlocal at
        m = re.compile(r"[\s,]*([01])" if flag else r"[\s,]*([-+]?(?:\d+\.?\d*|\.\d+)(?:e[-+]?\d+)?)").match(d, at)
        assert m, (d, at)
        at = m.end()
        return float(m.group(1))

    while True:
        m = re.compile(r"[\s,]*").match(d, at)
        at = m.end()
        if at >= len(d):
            return out
        if d[at].isalpha():
            cmd = d[at]
            at += 1
        up, rel = cmd.upper(), cmd.islower()
        v = [take(up == "A" and i in (3, 4)) for i in range(COUNT[up])]
        ox, oy = (x, y) if rel else (0.0, 0.0)
        kept, back = back, None
        if up == "M":
            x, y = v[0] + ox, v[1] + oy
            sx, sy, cmd = x, y, "l" if rel else "L"
        elif up in "LHV":
            nx = v[0] + ox if up != "V" else x
            ny = v[-1] + oy if up != "H" else y
            out.append(line(x, y, nx, ny))
            x, y = nx, ny
        elif up in "CS":
            if up == "S":
                first = (2 * x - kept[0], 2 * y - kept[1]) if kept else (x, y)
                p = [*first, *(n + (oy if i % 2 else ox) for i, n in enumerate(v))]
            else:
                p = [n + (oy if i % 2 else ox) for i, n in enumerate(v)]
            out.append(cubic(x, y, *p))
            back = (p[2], p[3])
            x, y = p[4], p[5]
        elif up == "A":
            nx, ny = v[5] + ox, v[6] + oy
            out += svg_arc(x, y, *v[:5], nx, ny)
            x, y = nx, ny
        elif up == "Z":
            if (x, y) != (sx, sy):
                out.append(line(x, y, sx, sy))
            x, y = sx, sy
        else:
            raise SystemExit(f"unsupported path command {cmd}")


def shape(kind, a):
    g = lambda key: float(a.get(key, 0))
    if kind == "path":
        return path(a["d"])
    if kind == "circle":
        return [arc(g("cx"), g("cy"), g("r"), 0, 2 * math.pi)]
    if kind == "line":
        return [line(g("x1"), g("y1"), g("x2"), g("y2"))]
    if kind == "ellipse":
        cx, cy, rx, ry, q = g("cx"), g("cy"), g("rx"), g("ry"), 0.5523
        return [cubic(cx + a * rx, cy + b * ry, cx + a * rx + c * rx * q, cy + b * ry + d * ry * q,
                      cx + c * rx + a * rx * q, cy + d * ry + b * ry * q, cx + c * rx, cy + d * ry)
                for a, b, c, d in ((1, 0, 0, 1), (0, 1, -1, 0), (-1, 0, 0, -1), (0, -1, 1, 0))]
    if kind == "polyline":
        p = [float(n) for n in re.findall(r"-?[\d.]+", a["points"])]
        return [line(*p[i:i + 4]) for i in range(0, len(p) - 2, 2)]
    if kind == "rect":
        x, y, w, h, r = g("x"), g("y"), g("width"), g("height"), g("rx") or g("ry")
        return path(f"M{x + r} {y}H{x + w - r}A{r} {r} 0 0 1 {x + w} {y + r}V{y + h - r}A{r} {r} 0 0 1 {x + w - r} {y + h}"
                    f"H{x + r}A{r} {r} 0 0 1 {x} {y + h - r}V{y + r}A{r} {r} 0 0 1 {x + r} {y}")
    raise SystemExit(f"unsupported shape {kind}")


def main():
    root = sys.argv[1]
    version = json.load(open(os.path.join(root, "package.json")))["version"]
    print("namespace bloodquery\n")
    print(f"// Written by scripts/icons.py from Lucide {version}. ISC licence, see notices/lucide.txt.")
    print("fn draw_icon(mut c:ui.canvas.Ctx,k:f32,st:ui.canvas.StrokeStyle,name:str) {")
    word = "if"
    for ours, theirs in ICONS.items():
        text = open(os.path.join(root, "dist", "esm", "icons", theirs + ".mjs")).read()
        nodes = re.findall(r'\[\s*"(path|circle|line|ellipse|polyline|rect)"\s*,\s*\{(.*?)\}\s*\]', text, re.S)
        assert nodes, theirs
        print(f'    {word} name=="{ours}" {{')
        word = "else if"
        for kind, body in nodes:
            attrs = dict(re.findall(r'(\w+):\s*"([^"]*)"', body))
            for stroke in shape(kind, attrs):
                print(f"        {stroke}")
        print("    }")
    print("}")


main()
