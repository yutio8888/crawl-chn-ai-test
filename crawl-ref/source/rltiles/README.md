# Reproducing a tile build

Run from `crawl-ref/source` in a clean checkout. The audit, comparison sheets
and optional WebP encoder use Python 3 and Pillow. Use separate build copies
for local Tiles and WebTiles.

```sh
out="$(pwd)/../../tile-audit-out"
mkdir -p "$out/manifest"
make -j4 TILES=y TILE_MANIFEST="$out/manifest"
python3 rltiles/tool/test_tilegen.py
python3 rltiles/tool/check_atlas.py "$out/manifest"
python3 util/tile-audit.py --manifest-dir "$out/manifest" --atlas-dir rltiles -o "$out/audit.json"
python3 util/test-tile-clean.py
python3 util/tile-clean.py
node util/test-webtiles-grid.js
node util/test-webtiles-atlases.js
```

Each page has JSON metadata and a concatenated stream of logical RGBA8
canvases, in enumeration order, after transforms and before cropping. RGB is
zeroed wherever alpha is zero. Keep these files out of the distribution.
The checker compares the decoded atlas, gutters and both coordinate tables
against the manifest. The audit reports physical areas in pixels. An
unreferenced source or low-alpha flag is a review candidate only.

For an isolated packing comparison, use the same flags on both builds.
Replace `TILES=y` with `WEBTILES=y` in the second checkout. For example,

```sh
make -j4 WEBTILES=y TILE_GUTTER=1 TILE_DEDUP=1 TILE_PNG_OPT=1 TILE_WEBP=y
```

* `TILE_GUTTER=1` or `2` duplicates each sprite's edge and corner pixels.
  This protects level-zero bilinear taps. It cannot isolate whole-page mipmaps.
* `TILE_DEDUP=1` shares byte-identical rectangles within a page. Either
  packing flag selects deterministic skyline placement without changing IDs.
* `TILE_PNG_OPT=1` uses unfiltered RGBA rows and level-nine compression.
  Compare file sizes on each new asset set.
* `TILE_WEBP=y` additionally selects smaller verified lossless WebP pages
  on WebTiles. See `../webserver/README.md` for deployment and cache behavior.

All switches default off. Rebuild without the flags to roll back and deploy
the binary, atlases, metadata and client together. Set `tile_sampling = pixel`
in the player configuration for nearest sampling, including small local
viewports. The default `legacy` preserves previous filtering.

## Floor review

`tile-clean.py` always writes candidates outside the source tree. Its
`--apply` flag only repairs explicitly listed non-floor images.
The sheets pair originals with trials. Within each family the rows show
darkest, brightest and highest central texture activity, with bare ground,
a black bear, a polar bear and a small ring. The last row group is a synthetic
Depths transition inspired by the conditional FTILE in minmay_skeleton_keep.
It does not represent Crypt or indicate monster presence. Keep the original
floors until in-game recognition tests include both positive and negative
scenes. The brightness gap and texture ratio are screening metrics only.
