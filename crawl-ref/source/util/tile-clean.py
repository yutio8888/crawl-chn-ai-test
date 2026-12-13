#!/usr/bin/env python3
"""Generate comparison sheets. --apply only writes reviewed non-floor repairs."""
import argparse
import json
from pathlib import Path
from statistics import median

from PIL import Image, ImageDraw

from tile_metrics import ROOT, baseline, floors, measure, read

# Non-rimmed, centred and bottom-aligned in tiletex and cell_renderer.
# No paper doll parts, composed images or opaque oversized terrain.
SIZES = {
    "dngn/altars/ashenzari": (30, 31),
    "dngn/statues/statue_depths_tengu": (32, 31),
    "dngn/trees/tree6": (32, 33),
    "dngn/trees/tree_fall3": (31, 32),
    "dngn/trees/tree_fall9": (31, 32),
    "dngn/trees/tree_petrified1": (31, 32),
    "dngn/trees/tree_petrified2": (31, 32),
    "dngn/trees/tree_petrified3": (30, 32),
    "mon/unique/parghit": (32, 31),
    "mon/unique/kit_karsonok": (31, 32),
    "mon/unique/shaolinok": (31, 32),
    "mon/unique/sideburnok": (31, 32),
}
# Detached black pixels outside the silhouette. Do not threshold effects.
SPECKS = {"item/armour/headgear/hat2": (0, 30, 12),
          "item/weapon/flail3": (1, 19, 2)}
OVERLAYS = ["mon/animals/black_bear", "mon/animals/polar_bear", "item/ring/gold"]


def repair(name, im):
    if name in SPECKS:
        x, y, alpha = SPECKS[name]
        pixel = im.getpixel((x, y))
        if pixel[3] == 0:
            return im
        area = im.getchannel("A").crop((x-3, y-3, x+4, y+4))
        if pixel != (0, 0, 0, alpha) or sum(area.tobytes()) != alpha:
            raise ValueError(f"{name}: recheck detached pixel")
        result = im.copy()
        result.putpixel((x, y), (0, 0, 0, 0))
        return result
    if im.size == (32, 32):
        return im
    if im.size != SIZES[name]:
        raise ValueError(f"{name}: unexpected dimensions")
    x, y = 16 - im.width // 2, 32 - im.height
    left, top, right, bottom = im.getchannel("A").getbbox()
    if left+x < 0 or top+y < 0 or right+x > 32 or bottom+y > 32:
        raise ValueError(f"{name}: would clip visible pixels")
    result = Image.new("RGBA", (32, 32))
    result.paste(im, (x, y))
    return result


def tune(family, image):
    """Attenuate strict local extrema only. Leave lines and joints intact."""
    result = image.copy()
    light = image.convert("L").load()
    for y in range(8, 24):
        for x in range(8, 24):
            neighbours = [light[x+i, y+j] for i in (-1, 0, 1)
                          for j in (-1, 0, 1) if i or j]
            level = light[x, y]
            if level > max(neighbours):
                direction = -1
            elif level < min(neighbours) and family == "necro_squares":
                direction = 1
            else:
                continue
            gap = abs(level - median(neighbours))
            cap = {"white_marble": 10, "necro_squares": 2, "grey_dirt_b": 1}[family]
            delta = min(cap, int(gap / 4)) * direction
            r, g, b, a = image.getpixel((x, y))
            rgb = (r+delta, g+delta, b+delta)
            if a == 255 and min(rgb) >= 0 and max(rgb) <= 255:
                result.putpixel((x, y), (*rgb, a))
    return result


def scene(group, overlays):
    images = list(group.values())
    stats = [measure([image]) for image in images]
    indices = range(len(images))
    selected = [min(indices, key=lambda i: stats[i]["mean"]),
                max(indices, key=lambda i: stats[i]["mean"]),
                max(indices, key=lambda i: stats[i]["H"])]
    result = Image.new("RGBA", (128, 96))
    for row, idx in enumerate(selected):
        for col, overlay in enumerate([None] + overlays):
            pos = col*32, row*32
            result.paste(images[idx], pos)
            if overlay:
                result.alpha_composite(overlay, pos)
    return result


def sheet(before, after, path, scale):
    overlays = [read(ROOT / (name + ".png")) for name in OVERLAYS]
    width, height = 128*scale, 96*scale
    out = Image.new("RGB", (2*width+48, 4*(height+40)+36), "#252832")
    draw = ImageDraw.Draw(out)
    for col, groups in enumerate([before, after]):
        x = 16 + col*(width+16)
        draw.text((x, 10), ("Original", "Trial")[col], "white")
        for row, name in enumerate([*after, "Depths boundary"]):
            y = 36 + row*(height+40)
            if name == "Depths boundary":
                image = Image.new("RGBA", (128, 96))
                for i in range(12):
                    family = "grey_dirt_b" if i % 4 < 2 else "necro_squares"
                    pool = list(groups[family].values())
                    image.paste(pool[i % len(pool)], (i % 4 * 32, i // 4 * 32))
                for i, overlay in enumerate(overlays):
                    image.alpha_composite(overlay, (32*i, 32))
            else:
                image = scene(groups[name], overlays)
            draw.text((x, y), name, "#bfdef5")
            out.paste(image.resize((width, height), Image.Resampling.NEAREST), (x, y+20))
    out.save(path)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--apply", action="store_true", help="repair listed sprites only")
    parser.add_argument("--out", type=Path, default=ROOT.parents[2] / "tile-audit-out")
    args = parser.parse_args()
    folder = args.out / "trial"
    if folder.resolve().is_relative_to(ROOT.resolve()):
        parser.error("trial output must be outside rltiles")
    folder.mkdir(parents=True, exist_ok=True)
    before = floors(ROOT)
    after = {}
    changed = {}
    for family, group in before.items():
        if family == "grey_dirt":
            continue
        after[family] = {}
        for filename, image in group.items():
            result = tune(family, image)
            result.save(folder / filename)
            after[family][filename] = result
            changed[filename] = sum(p != q for p, q in zip(
                image.convert("L").tobytes(), result.convert("L").tobytes()))
    report = dict(before=baseline(before), trial=baseline(after), changed=changed)
    (args.out / "trial.json").write_text(json.dumps(report, indent=2) + "\n")
    for scale in (1, 4):
        sheet(before, after, args.out / f"floors-{scale}x.png", scale)
    pending = {}
    for name in sorted(SIZES.keys() | SPECKS.keys()):
        path = ROOT / (name + ".png")
        image = read(path)
        result = repair(name, image)
        if result is not image:
            pending[path] = result
    print(f"{len(pending)} sprite repairs pending. Floor trials in {folder}")
    if args.apply:
        for path, image in pending.items():
            image.save(path, optimize=True)


if __name__ == "__main__":
    main()
