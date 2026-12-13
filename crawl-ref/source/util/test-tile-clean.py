"""Offline invariants for the conservative floor trial and sprite repairs."""
from pathlib import Path
import runpy
import unittest

from PIL import Image
from tile_metrics import ROOT, baseline, floors, read

clean = runpy.run_path(str(Path(__file__).with_name("tile-clean.py")))


class TileTests(unittest.TestCase):
    def test_floor_trial(self):
        original = floors(ROOT)
        trial = {}
        for family, group in original.items():
            if family == "grey_dirt":
                continue
            trial[family] = {}
            for key, im in group.items():
                candidate = clean["tune"](family, im)
                trial[family][key] = candidate
                for i in range(1024):
                    pos = i % 32, i // 32
                    old, new = im.getpixel(pos), candidate.getpixel(pos)
                    if new != old:
                        self.assertTrue(all(8 <= n < 24 for n in pos))
                        self.assertEqual(old[3], new[3])
                        self.assertEqual(len({a-b for a, b in zip(old[:3], new[:3])}), 1)
        before, after = baseline(original), baseline(trial)
        for metric, value in before["depths"].items():
            self.assertGreaterEqual(after["depths"][metric], value)
        for name in trial:
            self.assertLess(after["families"][name]["H"], before["families"][name]["H"])

    def test_visible_overhang(self):
        im = Image.new("RGBA", (32, 33))
        im.putpixel((0, 0), (50, 40, 30, 1))
        with self.assertRaises(ValueError):
            clean["repair"]("dngn/trees/tree6", im)

    def test_applied_repairs_are_stable(self):
        for name in [*clean["SIZES"], *clean["SPECKS"]]:
            im = read(ROOT / (name + ".png"))
            self.assertIs(clean["repair"](name, im), im)


if __name__ == "__main__":
    unittest.main()
