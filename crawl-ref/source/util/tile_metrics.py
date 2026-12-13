"""Shared source-tile measurements. All coordinates are half-open."""
from pathlib import Path
from statistics import fmean, pstdev

from PIL import Image

ROOT = Path(__file__).resolve().parents[1] / "rltiles"
FAMILIES = {
    "grey_dirt": "grey_dirt[0-7]",
    "grey_dirt_b": "grey_dirt_b_[0-7]",
    "necro_squares": "necro_squares[01][0-9]",
    "white_marble": "white_marble[0-9]",
}


def read(path):
    with Image.open(path) as image:
        return image.convert("RGBA")


def floors(root):
    folder = root / "dngn/floor"
    result = {}
    for family, pattern in FAMILIES.items():
        paths = sorted(folder.glob(pattern + ".png"))
        if not paths:
            raise ValueError(f"Missing {family} in {folder}")
        result[family] = {p.name: read(p) for p in paths}
    return result


def measure(images):
    values, edges = [], []
    for image in images:
        if image.size != (32, 32):
            raise ValueError(f"Unexpected floor size {image.size}")
        grey = image.convert("L")
        values.extend(grey.tobytes())
        pixels = grey.load()
        for y in range(8, 24):
            for x in range(8, 24):
                if x > 8:
                    edges.append(abs(pixels[x, y] - pixels[x - 1, y]))
                if y > 8:
                    edges.append(abs(pixels[x, y] - pixels[x, y - 1]))
    return dict(count=len(images), mean=round(fmean(values), 4),
                stdev=round(pstdev(values), 4), H=round(fmean(edges), 4))


def baseline(groups):
    stats = {name: measure(group.values()) for name, group in groups.items()}
    dirt, stone = stats["grey_dirt_b"], stats["necro_squares"]
    # Only the Depths FTILE condition in minmay_skeleton_keep, not Crypt.
    return dict(families=stats, depths=dict(
        mean_gap=round(stone["mean"] - dirt["mean"], 4),
        H_ratio=round(stone["H"] / dirt["H"], 4) if dirt["H"] else None))
