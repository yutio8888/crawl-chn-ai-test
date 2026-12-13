#!/usr/bin/env python3
"""Read-only rltiles audit (Pillow). Write JSON to stdout or --output."""
import argparse
from collections import Counter, defaultdict
from hashlib import sha256
import json
from pathlib import Path
import sys

from PIL import ImageFilter

from tile_metrics import ROOT, baseline, floors, read


def inspect(path):
    im = read(path)
    alpha = im.getchannel("A")
    hist = alpha.histogram()
    low = sum(hist[1:30])
    isolated = []
    if low:
        nearby = alpha.filter(ImageFilter.MaxFilter(5)).tobytes()
        isolated = [[i % im.width, i // im.width, a]
                    for i, a in enumerate(alpha.tobytes())
                    if 0 < a < 30 and nearby[i] < 30]
    digest = sha256(im.tobytes()).hexdigest()
    im.paste((0, 0, 0, 0), mask=alpha.point(lambda a: 255 if not a else 0))
    return dict(size=im.size, bbox=alpha.getbbox(), low=low, isolated=isolated,
                rgba=digest, visible=sha256(im.tobytes()).hexdigest())


def atlas_stats(directory):
    pages = {}
    for page in ("floor", "wall", "feat", "main", "player", "gui", "icons"):
        path = directory / (page + ".png")
        w, h = read(path).size
        pages[page] = dict(size=[w, h], bytes=path.stat().st_size,
                           sha256=sha256(path.read_bytes()).hexdigest(),
                           rgba_bytes=4*w*h,
                           pot_bytes=4 << ((w-1).bit_length() + (h-1).bit_length()))
    return pages


def audit(root):
    files, sizes = {}, Counter()
    groups = {key: defaultdict(list) for key in ("rgba", "visible")}
    review, risks, isolated = [], [], []
    for path in sorted(root.rglob("*.png")):
        name = path.relative_to(root)
        if len(name.parts) == 1 or "UNUSED" in name.parts:
            continue
        key = name.as_posix()
        row = files[key] = inspect(path)
        w, h = row["size"]
        sizes[f"{w}x{h}"] += 1
        if (w, h) not in ((32, 32), (32, 48), (20, 20), (8, 14), (6, 14)):
            review.append(key)
        if row["low"] >= 5:
            risks.append(key)
        if row["isolated"]:
            isolated.append(key)
        for kind, index in groups.items():
            index[w, h, row[kind]].append(key)
    duplicates = {k: [g for g in index.values() if len(g) > 1]
                  for k, index in groups.items()}
    return dict(count=len(files), sizes=sizes, review=review, low_alpha=risks,
                isolated=isolated, duplicates=duplicates,
                floors=baseline(floors(root)), files=files)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=ROOT)
    parser.add_argument("--atlas-dir", type=Path)
    parser.add_argument("-o", "--output", type=Path)
    args = parser.parse_args()
    report = audit(args.root)
    if args.atlas_dir:
        report["pages"] = atlas_stats(args.atlas_dir)
    summary = {k: report[k] for k in ("count", "sizes", "floors")}
    summary.update({k: len(report[k]) for k in ("review", "low_alpha", "isolated")})
    summary["duplicates"] = {k: len(v) for k, v in report["duplicates"].items()}
    print(json.dumps(summary, indent=2), file=sys.stderr)
    data = json.dumps(report, sort_keys=True, ensure_ascii=False) + "\n"
    if args.output:
        args.output.write_text(data, encoding="utf-8")
    else:
        sys.stdout.write(data)


if __name__ == "__main__":
    main()
