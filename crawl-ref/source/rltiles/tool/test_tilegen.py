"""Offline regression cases. Run after make -C rltiles TILES=y."""
import json
import subprocess
import tempfile
import unittest
from pathlib import Path

from PIL import Image

from check_atlas import check_page

TOOL = Path(__file__).resolve().parent


class TilegenTest(unittest.TestCase):
    def test_manifest_layers(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for name in ("body", "wing", "blood", "mud"):
                Image.new("RGBA", (32, 32), (40, 60, 80, 128)).save(root / f"{name}.png")
            (root / "dc-test.txt").write_text(
                "%name test\nbody BODY\n%back blood mud\n%corpse 1\n"
                "body CORPSE\n%start\n%compose wing\n%compose enum:BODY\n"
                "%finish WINGED\n%corpse 0\n%back none\n%repeat WINGED COPY\n"
                "%start\n%blank 32 32\n%finish BLANK\n"
                "%texture wing\n%back mud\nbody PAINTED\n%texture none\n"
                "%back none\n%repeat PAINTED REUSED\n"
            )
            subprocess.run([TOOL / "tilegen.elf", "-m", ".", "dc-test.txt"],
                           cwd=root, check=True)
            tiles = json.loads((root / "test.json").read_text())["tiles"]
            self.assertEqual([t["source"] for t in tiles], ["body.png"] * 4 + [None] + ["body.png"] * 2)
            self.assertEqual([t["background"] for t in tiles],
                             [None, "mud.png", "blood.png", "blood.png", None] + ["mud.png"] * 2)
            self.assertEqual(tiles[2]["layers"], ["blood.png", "wing.png", "body.png"])
            self.assertEqual(tiles[3]["layers"], tiles[2]["layers"])
            self.assertEqual(tiles[4]["layers"], [None])
            self.assertTrue(all(not t["textures"] for t in tiles[:5]))
            for t in tiles[5:]:
                self.assertEqual(t["layers"], ["mud.png", "body.png"])
                self.assertEqual(t["textures"], ["wing.png"])

    def test_shrink(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            commands = ["%name test"]
            cases = {}
            for i, (w, h, points) in enumerate([
                (32, 32, [(0, 0)]), (32, 32, [(0, 31)]),
                (32, 32, [(31, 0)]), (32, 32, [(31, 31)]),
                (1, 32, [(0, 7), (0, 20)]), (32, 1, [(5, 0), (31, 0)]),
                (32, 32, []), (32, 48, [(12, 7), (1, 47)]),
            ]):
                im = Image.new("RGBA", (w, h))
                for point in points:
                    im.putpixel(point, (170, 57, 100, 1))
                cases[f"case{i}"] = im
            cases["spear"] = Image.open(TOOL.parent / "effect/crystal_spear1.png").convert("RGBA")
            for key, im in cases.items():
                im.save(root / f"{key}.png")
                commands.append(f"{key} {key.upper()}")
            commands.extend(["%shrink 0", "spear FULL", "%shrink 1",
                             "%corpse 1", "spear CORPSE"])
            (root / "dc-test.txt").write_text("\n".join(commands) + "\n")
            subprocess.run([TOOL / "tilegen.elf", "-i", "-c", "-m", ".", "dc-test.txt"],
                           cwd=root, check=True)
            self.assertEqual(check_page(root, root, "test"), 0)
            manifest = json.loads((root / "test.json").read_text())
            tiles = manifest["tiles"]
            self.assertEqual(len(tiles), len(cases) + 2)
            for t, image in zip(tiles, cases.values()):
                x, y = t["offset"]
                sx, sy, ex, ey = t["rect"]
                self.assertEqual((x, y, x + ex - sx, y + ey - sy),
                                 image.getchannel("A").getbbox() or (0, 0, 0, 0))
            self.assertEqual(tiles[-2]["offset"], [0, 0])
            self.assertEqual(tiles[-1]["size"], [32, 32])
            self.assertNotEqual(tiles[-1]["hash"], tiles[-2]["hash"])
            atlas = Image.open(root / "test.png")
            sx, sy, _, _ = tiles[-3]["rect"]
            self.assertEqual(atlas.getpixel((sx + 25, sy))[3], 255)
            if manifest["dedup"]:
                self.assertEqual(tiles[0]["rect"], tiles[1]["rect"])
                self.assertNotEqual(tiles[0]["offset"], tiles[1]["offset"])
            # Inject a sentinel into a protected corner or corrupt the JS table.
            if manifest["gutter"]:
                atlas.putpixel((sx - 1, sy - 1), (255, 0, 255, 255))
                atlas.save(root / "test.png")
                with self.assertRaisesRegex(ValueError, "invalid gutter"):
                    check_page(root, root, "test")
            js = root / "tileinfo-test.js"
            js.write_text(js.read_text().replace("w: 32", "w: 33", 1))
            with self.assertRaisesRegex(ValueError, "coordinate table mismatch"):
                check_page(root, root, "test")


if __name__ == "__main__":
    unittest.main()
