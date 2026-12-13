#!/usr/bin/env python3
"""Read-only rltiles audit (Pillow). Write JSON to stdout or --output."""
import argparse
from collections import Counter, defaultdict
from hashlib import sha256
import json
import posixpath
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


def add_manifests(report, directory):
    files = report["files"]
    report["layout"] = {}
    for name in ("floor", "wall", "feat", "main", "player", "gui", "icons"):
        data = json.loads((directory / (name + ".json")).read_text())
        for source in sorted(set(data["inputs"])):
            if source.endswith(".png"):
                path = posixpath.normpath(source)
                if path not in files:
                    raise ValueError(f"{name}: missing source {path}")
                files[path].setdefault("pages", []).append(name)
        rectangles = Counter(tuple(tile["rect"]) for tile in data["tiles"])
        g = data["gutter"]
        allocated = body = shared = 0
        for (x, y, right, bottom), count in rectangles.items():
            w, h = right - x, bottom - y
            if not (0 <= x <= right <= data["width"] and 0 <= y <= bottom <= data["height"]):
                raise ValueError(f"{name}: out of bounds rectangle")
            if w and h:
                allocated += (w + 2*g) * (h + 2*g)
                body += w*h
                shared += (count-1) * w*h
        report["layout"][name] = dict(tiles=len(data["tiles"]), body=body,
            shared=shared, padding=allocated-body,
            unused=data["width"]*data["height"]-allocated)
    report["unreferenced"] = [p for p, row in files.items() if "pages" not in row]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=ROOT)
    parser.add_argument("--manifest-dir", type=Path)
    parser.add_argument("--atlas-dir", type=Path)
    parser.add_argument("-o", "--output", type=Path)
    args = parser.parse_args()
    report = audit(args.root)
    if args.manifest_dir:
        add_manifests(report, args.manifest_dir)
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
