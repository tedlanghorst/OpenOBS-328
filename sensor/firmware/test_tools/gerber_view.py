# Minimal Gerber viewer: draws flashes, traces and regions of top/bottom copper in a window.
import re, sys
import matplotlib; matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle, Circle, Polygon
gdir, out, x0, x1, y0, y1 = sys.argv[1], sys.argv[2], *map(float, sys.argv[3:7])
def parse(path):
    aps = {}; flashes = []; segs = []; regions = []
    cur = None; x = y = 0.0; inreg = False; poly = []
    for line in open(path):
        line = line.strip()
        m = re.match(r"%ADD(\d+)([A-Z0-9]+),([^*]*)\*%", line)
        if m:
            aps[int(m.group(1))] = (m.group(2), m.group(3)); continue
        if line.startswith("G36"): inreg = True; poly = []; continue
        if line.startswith("G37"):
            inreg = False
            if poly: regions.append(poly)
            continue
        m = re.match(r"^D(\d+)\*$", line)
        if m and int(m.group(1)) >= 10: cur = int(m.group(1)); continue
        m = re.match(r"^(?:G0[123])?(?:X(-?\d+))?(?:Y(-?\d+))?(?:I-?\d+)?(?:J-?\d+)?D0([123])\*$", line)
        if m:
            nx = int(m.group(1)) / 1e5 if m.group(1) else x
            ny = int(m.group(2)) / 1e5 if m.group(2) else y
            op = m.group(3)
            if inreg:
                if op == "2":
                    if poly: regions.append(poly)
                    poly = [(nx, ny)]
                else: poly.append((nx, ny))
            elif op == "1": segs.append((x, y, nx, ny, cur))
            elif op == "3": flashes.append((nx, ny, cur))
            x, y = nx, ny
    return aps, flashes, segs, regions
def size(ap):
    kind, p = ap; v = [float(t) for t in re.findall(r"-?\d+\.?\d*", p)]
    if kind == "C": return v[0], v[0], True
    if kind in ("R", "O"): return v[0], v[1], False
    if kind.startswith("MACRO"):
        w, h, rot = v[0], v[1], v[2]
        return (h, w, False) if abs(rot) == 90 else (w, h, False)
    return 0.3, 0.3, True
fig, ax = plt.subplots(figsize=(14, 14 * (y1 - y0) / (x1 - x0)))
for fname, col, z in (("Gerber_BottomLayer.GBL", "tab:red", 1), ("Gerber_TopLayer.GTL", "tab:blue", 2)):
    aps, flashes, segs, regions = parse(f"{gdir}/{fname}")
    for poly in regions:
        if len(poly) > 2: ax.add_patch(Polygon(poly, closed=True, fc=col, ec="none", alpha=0.18, zorder=z))
    for (ax_, ay, bx, by, a) in segs:
        w = size(aps[a])[0] if a in aps else 0.2
        ax.plot([ax_, bx], [ay, by], color=col, lw=max(w * 14 / (x1 - x0) * 72 / 1, 0.5), alpha=0.55, solid_capstyle="round", zorder=z)
    for (fx, fy, a) in flashes:
        w, h, circ = size(aps[a])
        if circ: ax.add_patch(Circle((fx, fy), w / 2, fc=col, ec="k", lw=0.6, alpha=0.8, zorder=z + 2))
        else: ax.add_patch(Rectangle((fx - w / 2, fy - h / 2), w, h, fc=col, ec="k", lw=0.6, alpha=0.8, zorder=z + 2))
for line in open(f"{gdir}/Drill_PTH_Through_Via.DRL"):
    m = re.match(r"X(\d+)Y(\d+)", line.strip())
    if m: ax.add_patch(Circle((int(m.group(1)) / 1e3, int(m.group(2)) / 1e3), 0.15, fc="yellow", ec="k", lw=0.8, zorder=9))
ax.set_xlim(x0, x1); ax.set_ylim(y0, y1); ax.set_aspect("equal"); ax.grid(True, lw=0.3)
ax.set_title("blue = top copper, red = bottom copper, yellow = vias (mm)")
fig.savefig(out, dpi=110, bbox_inches="tight")
