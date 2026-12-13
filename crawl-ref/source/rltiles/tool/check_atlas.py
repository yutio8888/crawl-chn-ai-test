#!/usr/bin/env python3
"""Check a make TILES=y TILE_MANIFEST=<existing-directory> build (Pillow)."""
import argparse
import json
import re
from pathlib import Path

from PIL import Image


def check_page(directory, atlas_dir, name):
    manifest = json.loads((directory / f"{name}.json").read_text())
    atlas = Image.open(atlas_dir / f"{name}.png")
    atlas.load()
    if (manifest["page"] != name or atlas.mode != "RGBA"
            or atlas.size != (manifest["width"], manifest["height"])):
        raise ValueError(f"{name}: wrong page, size or format")
    entries = manifest["tiles"]
    meta = [t["size"] + t["offset"] + t["rect"] for t in entries]
    for filename, pattern in [
        (f"tiledef-{name}.cc", r"tile_info\(([\d, ]+)\)"),
        (f"tileinfo-{name}.js", r"\{(w: [\w,: ]+)\}"),
    ]:
        rows = re.findall(pattern, (atlas_dir / filename).read_text())
        if not meta or meta != [list(map(int, re.findall(r"\d+", r))) for r in rows]:
            raise ValueError(f"{filename}: coordinate table mismatch")

    failures = 0
    occupied = Image.new("L", atlas.size)
    seen = set()
    g = manifest["gutter"]
    with (directory / f"{name}.rgba").open("rb") as data:
        for i, tile in enumerate(entries):
            sx, sy, ex, ey = tile["rect"]
            w, h = tile["size"]
            x, y = tile["offset"]
            label = f"{name}[{i}] {tile['list']}:{tile['line']} {tile['names']}"
            if not (0 <= sx <= ex <= atlas.width and 0 <= sy <= ey <= atlas.height
                    and 0 <= x <= w - (ex - sx) and 0 <= y <= h - (ey - sy)):
                raise ValueError(f"{label}: invalid coordinates")
            actual = Image.new("RGBA", (w, h))
            rect = tuple(tile["rect"])
            if ex > sx and ey > sy:
                padded = (sx - g, sy - g, ex + g, ey + g)
                if sx < g or sy < g or ex + g > atlas.width or ey + g > atlas.height:
                    raise ValueError(f"{label}: out-of-range gutter")
                if occupied.crop(padded).getbbox():
                    if not manifest.get("dedup") or rect not in seen:
                        raise ValueError(f"{label}: overlapping tiles")
                occupied.paste(255, padded)
                seen.add(rect)
                actual.paste(atlas.crop(rect), (x, y))
                for j in range(sy - g, ey + g):
                    for k in range(sx - g, ex + g):
                        if sx <= k < ex and sy <= j < ey:
                            continue
                        ref = (min(max(k, sx), ex - 1), min(max(j, sy), ey - 1))
                        if atlas.getpixel((k, j)) != atlas.getpixel(ref):
                            raise ValueError(f"{label}: invalid gutter at {(k, j)}")
            if data.read(w * h * 4) != actual.tobytes():
                print(f"{label}: RGBA mismatch")
                failures += 1
        if data.read(1):
            raise ValueError(f"{name}: trailing RGBA data")
    print(f"{name}: {len(entries)} tiles, {failures} mismatches")
    return failures


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path)
    parser.add_argument("--atlas-dir", type=Path, default=Path(__file__).resolve().parents[1])
    args = parser.parse_args()
    pages = ("floor", "wall", "feat", "main", "player", "gui", "icons")
    if sum(check_page(args.directory, args.atlas_dir, name) for name in pages):
        raise SystemExit(1)
