"""Pin the bytes used to name a WebTiles client for the lifetime of its games."""

import hashlib
import json
import mimetypes
import struct
from pathlib import Path
from weakref import WeakValueDictionary

import tornado.template
import tornado.web

from webtiles import config


def _read_tree(root):
    return {path.relative_to(root).as_posix(): path.read_bytes()
            for path in root.rglob('*') if path.is_file()}


def _atlas_sources(static, digests):
    # A partial upgrade or an old WebP left in a deployment directory must
    # never win over the current PNG, even when dimensions are unchanged.
    try:
        candidates = json.loads(static.get('tile-webp.json', b'{}'))
    except ValueError:
        candidates = {}
    sources = {}
    for name in ('floor', 'wall', 'feat', 'main', 'player', 'icons', 'gui'):
        png, webp = name + '.png', name + '.webp'
        data = static.get(png, b'')
        if len(data) < 24 or not data.startswith(b'\x89PNG\r\n\x1a\n'):
            continue
        width, height = struct.unpack_from('>II', data, 16)
        use_webp = (isinstance(candidates, dict) and webp in static
                    and candidates.get(name) == [digests[png], digests[webp]])
        sources[name] = (width, height, use_webp)
    return sources


class GameClient:
    # Games (including games with no watchers) hold strong references. Share
    # identical releases and release their storage when the last game exits.
    versions = WeakValueDictionary()

    @classmethod
    def load(cls, client_path, crawl_version):
        # Resolve a deployment symlink once, before reading either directory.
        root = Path(client_path).resolve()
        static = _read_tree(root / 'static')
        templates = _read_tree(root / 'templates')
        if not static:
            raise FileNotFoundError(root / 'static')
        manifest = {
            'path': str(root),
            'crawl': crawl_version,
            'static': {name: hashlib.sha256(data).hexdigest()
                       for name, data in static.items()},
            'templates': {name: hashlib.sha256(data).hexdigest()
                          for name, data in templates.items()},
        }
        version = hashlib.sha256(json.dumps(manifest, sort_keys=True).encode()).hexdigest()
        existing = cls.versions.get(version)
        if existing:
            return existing

        loader = tornado.template.DictLoader(templates)
        name = 'game.html' if 'game.html' in templates else 'game.html.default'
        sources = _atlas_sources(static, manifest['static'])
        html = loader.load(name).generate(version=version, atlas_sources=sources)
        client = cls(version, static, html.decode())
        cls.versions[version] = client
        return client

    def __init__(self, version, static, html):
        self.version = version
        self.static = static
        self.html = html


class GameDataHandler(tornado.web.RequestHandler):
    def get(self, url_path):
        version, path = url_path.split('/', 1)
        client = GameClient.versions.get(version)
        if not client or path not in client.static:
            raise tornado.web.HTTPError(404)
        if config.get('game_data_no_cache'):
            self.set_header("Cache-Control", "no-cache, no-store, must-revalidate")
            self.set_header("Pragma", "no-cache")
            self.set_header("Expires", "0")
        else:
            self.set_header("Cache-Control", "public, max-age=31536000, immutable")
        mime_type = ('image/webp' if path.endswith('.webp') else
                     mimetypes.guess_type(path)[0] or 'application/octet-stream')
        self.set_header('Content-Type', mime_type)
        self.finish(client.static[path])

    head = get
