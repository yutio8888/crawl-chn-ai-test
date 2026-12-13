#!/usr/bin/env python3
"""Build optional lossless WebTiles copies. Publish the digest manifest last."""

import hashlib
import io
import json
from pathlib import Path
import sys

from PIL import Image


def generate(directory, names):
    manifest = {}
    total = 0
    selected = 0
    for name in names:
        png = (directory / (name + '.png')).read_bytes()
        target = directory / (name + '.webp')
        source = Image.open(io.BytesIO(png)).convert('RGBA')
        encoded = io.BytesIO()
        source.save(encoded, format='WEBP', lossless=True, exact=True, method=6)
        webp = encoded.getvalue()
        decoded = Image.open(io.BytesIO(webp)).convert('RGBA')
        if decoded.size != source.size or decoded.tobytes() != source.tobytes():
            raise ValueError('WebP changed RGBA pixels: ' + name)

        total += len(png)
        if 100 * len(webp) <= 95 * len(png):
            manifest[name] = [hashlib.sha256(data).hexdigest() for data in (png, webp)]
            target.write_bytes(webp)
            selected += len(webp)
        else:
            if target.exists():
                target.unlink()
            selected += len(png)
        print('%s: PNG %d, WebP %d, using %s' %
              (name, len(png), len(webp), 'WebP' if name in manifest else 'PNG'))

    (directory / 'tile-webp.json').write_text(json.dumps(manifest, sort_keys=True))
    print('Atlas bytes: %d -> %d' % (total, selected))


if __name__ == '__main__':
    generate(Path(sys.argv[1]), sys.argv[2:])
