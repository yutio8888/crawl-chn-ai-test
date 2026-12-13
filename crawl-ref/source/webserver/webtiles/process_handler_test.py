import os
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

import pytest
from tornado.testing import AsyncHTTPTestCase
from tornado.web import Application

from webtiles.game_data_handler import GameClient, GameDataHandler


def make_release(root):
    (root / 'templates').mkdir()
    (root / 'templates/game.html').write_text("v={{ version }}")
    (root / 'static/subdir').mkdir(parents=True)
    (root / 'static/main.png').write_bytes(b'old atlas')
    (root / 'static/subdir/tileinfo-main.js').write_text("old index")


@pytest.mark.parametrize('asset', [
    'static/main.png', 'static/subdir/tileinfo-main.js', 'templates/game.html',
])
def test_content_changes_without_size_or_mtime_change(tmp_path, asset):
    make_release(tmp_path)
    first = GameClient.load(tmp_path, 'v1')
    assert first is GameClient.load(tmp_path, 'v1')
    assert first.version != GameClient.load(tmp_path, 'v2').version
    path = tmp_path / asset
    stat = path.stat()
    path.write_bytes(b'X' + path.read_bytes()[1:])
    os.utime(path, ns=(stat.st_atime_ns, stat.st_mtime_ns))
    second = GameClient.load(tmp_path, 'v1')
    assert first.version != second.version
    assert first.html == "v=" + first.version
    assert first.static['main.png'] == b'old atlas'
    assert first.static['subdir/tileinfo-main.js'] == b'old index'


def test_missing_dir(tmp_path):
    with pytest.raises(FileNotFoundError):
        GameClient.load(tmp_path, None)


class TestClientHTTP(AsyncHTTPTestCase):
    def get_app(self):
        return Application([(r"/gamedata/([0-9a-f]*/.*)", GameDataHandler)])

    def test_pinned_versions(self):
        with TemporaryDirectory() as temp:
            root = Path(temp)
            make_release(root)
            first = GameClient.load(root, None)
            (root / 'static/main.png').write_bytes(b'new atlas')
            second = GameClient.load(root, None)

        old = '/gamedata/' + first.version + '/main.png'
        new = '/gamedata/' + second.version + '/main.png'
        with patch('webtiles.config.get', return_value=False):
            response = self.fetch(old)
            assert response.body == b'old atlas'
            assert response.headers['Content-Type'] == 'image/png'
            assert 'immutable' in response.headers['Cache-Control']
            assert self.fetch(new).body == b'new atlas'
            assert self.fetch(new + '.missing').code == 404
            assert self.fetch('/gamedata/deadbeef/main.png').code == 404
        with patch('webtiles.config.get', return_value=True):
            assert 'no-store' in self.fetch(old).headers['Cache-Control']


def test_template_only_advertises_matching_webp(tmp_path):
    import hashlib
    import json
    import struct

    make_release(tmp_path)
    template = Path(__file__).parents[1] / 'game_data/templates/game.html'
    (tmp_path / 'templates/game.html').write_bytes(template.read_bytes())
    png = b'\x89PNG\r\n\x1a\n' + b'\0' * 8 + struct.pack('>II', 1024, 128)
    webp = b'webp copy'
    root = tmp_path / 'static'
    (root / 'main.png').write_bytes(png)
    (root / 'main.webp').write_bytes(webp)
    digests = [hashlib.sha256(data).hexdigest() for data in (png, webp)]
    (root / 'tile-webp.json').write_text(json.dumps({'main': digests}))
    client = GameClient.load(tmp_path, None)
    assert client.html.count('data-png=') == 7
    assert 'data-width="1024" data-height="128"' in client.html
    assert 'data-webp="/gamedata/' + client.version + '/main.webp"' in client.html
    (root / 'main.png').write_bytes(png + b'changed')
    assert 'data-webp=' not in GameClient.load(tmp_path, None).html
    (root / 'main.png').write_bytes(png)
    (root / 'main.webp').write_bytes(webp + b'changed')
    assert 'data-webp=' not in GameClient.load(tmp_path, None).html
